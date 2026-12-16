#include "NarrationScreen.h"
#include "SharpTextRenderer.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include <allegro5/allegro.h>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <vector>

namespace {
	double smoothstep(double value) {
		value = std::clamp(value, 0.0, 1.0);
		return value * value * (3.0 - 2.0 * value);
	}
}

void
NarrationScreen::start(
	const std::string &next_subtitle,
	double duration_seconds
) {
	DataCenter *DC = DataCenter::get_instance();
	subtitle = next_subtitle;
	lines.clear();
	std::istringstream stream(subtitle);
	std::string line;
	while(std::getline(stream, line)) lines.push_back(line);
	if(lines.empty()) lines.emplace_back();
	reveal_frames.assign(lines.size(), -1);
	reveal_frames.front() = 0;
	visible_line_count = 1;
	elapsed_frames = 0;
	duration_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.0, duration_seconds) * DC->FPS)));
	active = true;
	finished = false;
}

void
NarrationScreen::update() {
	if(!active) return;
	++elapsed_frames;
	if(lines.size() > 1) {
		const double reveal_step =
			(duration_frames * 0.50) / (lines.size() - 1);
		while(visible_line_count < static_cast<int>(lines.size()) &&
			elapsed_frames >= static_cast<int>(std::round(
				reveal_step * visible_line_count))) {
			reveal_frames[visible_line_count] = elapsed_frames;
			++visible_line_count;
		}
	}
	if(elapsed_frames < duration_frames) return;
	active = false;
	finished = true;
}

void
NarrationScreen::advance_line() {
	if(!active || visible_line_count >= static_cast<int>(lines.size()))
		return;
	reveal_frames[visible_line_count] = elapsed_frames;
	++visible_line_count;
}

void
NarrationScreen::draw() const {
	if(!active) return;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *draw_font = font
		? font
		: FC->chinese[FontSize::MEDIUM];

	al_clear_to_color(al_map_rgb(0, 0, 0));
	if(!draw_font || subtitle.empty()) return;

	const double line_height = al_get_font_line_height(draw_font) * 1.45;
	const double total_height = line_height * lines.size();
	double y = (DC->window_height - total_height) / 2.0;
	const double progress = static_cast<double>(elapsed_frames) /
		std::max(1, duration_frames);
	// Reserve 1.5 seconds at each end of a five-second narration for a
	// clearly visible fade. The middle 40% remains fully opaque.
	constexpr double fade_fraction = 0.30;
	double global_alpha = 1.0;
	if(progress < fade_fraction)
		global_alpha = smoothstep(progress / fade_fraction);
	else if(progress > 1.0 - fade_fraction)
		global_alpha = smoothstep((1.0 - progress) / fade_fraction);
	const int line_fade_frames = std::max(1, static_cast<int>(std::round(
		duration_frames * 0.18)));
	for(std::size_t i = 0; i < lines.size(); ++i) {
		if(static_cast<int>(i) >= visible_line_count ||
			reveal_frames[i] < 0) {
			y += line_height;
			continue;
		}
		const double line_alpha = smoothstep(
			static_cast<double>(elapsed_frames - reveal_frames[i]) /
			line_fade_frames);
		SharpTextRenderer::draw_text(
			draw_font,
			al_map_rgba_f(
				1.0f, 1.0f, 1.0f,
				static_cast<float>(global_alpha * line_alpha)),
			static_cast<float>(DC->window_width / 2.0),
			static_cast<float>(y),
			ALLEGRO_ALIGN_CENTRE,
			lines[i].c_str());
		y += line_height;
	}
}

void
NarrationScreen::stop() {
	active = false;
	finished = false;
	elapsed_frames = 0;
	duration_frames = 0;
	visible_line_count = 0;
	subtitle.clear();
	lines.clear();
	reveal_frames.clear();
}
