#include "CodeLineAttack.h"
#include "../bullets/TextBullet.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../main_character.h"
#include "../Utils.h"
#include "BulletSound.h"
#include <algorithm>
#include "../ui/SharpTextRedirect.h"
#include <cmath>
#include <utility>

CodeLineAttack::CodeLineAttack(
	std::vector<CodeTokenSpec> token_specs,
	double y,
	double launch_delay_seconds,
	double launch_interval_seconds,
	double bullet_speed,
	int bullet_damage,
	double horizontal_speed,
	double movement_left,
	double movement_right,
	double vertical_speed,
	double movement_top,
	double movement_bottom
) :
	y(y),
	line_center_x(0),
	line_width(0),
	horizontal_speed(0),
	movement_left(0),
	movement_right(0),
	vertical_speed(0),
	movement_top(0),
	movement_bottom(0),
	elapsed_frames(0),
	launch_delay_frames(0),
	launch_interval_frames(1),
	next_token(0),
	bullet_speed(std::max(0.0, bullet_speed)),
	bullet_damage(std::max(0, bullet_damage)),
	line_font(nullptr),
	bullet_font(nullptr) {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	line_font = FC->cascadia_mono[FontSize::TINY];
	bullet_font = FC->cascadia_mono[FontSize::SMALL];
	GAME_ASSERT(line_font != nullptr && bullet_font != nullptr,
		"Cascadia Mono font is not loaded.");
	launch_delay_frames = static_cast<int>(
		std::round(std::max(0.0, launch_delay_seconds) * DC->FPS));
	launch_interval_frames = std::max(1, static_cast<int>(
		std::round(
			(std::max(0.0, launch_interval_seconds) + 0.3) * DC->FPS)));
	line_center_x = DC->game_field_width / 2.0;
	set_horizontal_motion(
		horizontal_speed,
		movement_left,
		movement_right);
	set_vertical_motion(
		vertical_speed,
		movement_top,
		movement_bottom);

	double total_width = 0;
	for(const CodeTokenSpec &spec : token_specs)
		total_width += al_get_text_width(line_font, spec.text.c_str());
	line_width = total_width;
	double cursor_x = -total_width / 2.0;
	for(CodeTokenSpec &spec : token_specs) {
		const double width = al_get_text_width(line_font, spec.text.c_str());
		tokens.push_back(Token{
			std::move(spec),
			cursor_x + width / 2.0,
			false});
		cursor_x += width;
	}
}

void
CodeLineAttack::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(horizontal_speed != 0 && DC->FPS > 0) {
		line_center_x += horizontal_speed / DC->FPS;
		if(line_center_x <= movement_left) {
			line_center_x = movement_left;
			horizontal_speed = std::abs(horizontal_speed);
		} else if(line_center_x >= movement_right) {
			line_center_x = movement_right;
			horizontal_speed = -std::abs(horizontal_speed);
		}
	}
	if(vertical_speed != 0 && DC->FPS > 0) {
		y += vertical_speed / DC->FPS;
		if(y <= movement_top) {
			y = movement_top;
			vertical_speed = std::abs(vertical_speed);
		} else if(y >= movement_bottom) {
			y = movement_bottom;
			vertical_speed = -std::abs(vertical_speed);
		}
	}

	++elapsed_frames;
	if(next_token >= tokens.size()) return;
	const int launch_frame = launch_delay_frames +
		static_cast<int>(next_token) * launch_interval_frames;
	if(elapsed_frames < launch_frame) return;

	if(!DC->hero || !DC->hero->shape) return;
	Token &token = tokens[next_token];
	if(token.spec.text.find_first_not_of(" \t") == std::string::npos) {
		token.launched = true;
		++next_token;
		return;
	}
	const Point start{
		line_center_x + token.offset_x,
		y + al_get_font_line_height(line_font) / 2.0};
	const Point target{
		DC->hero->shape->center_x(),
		DC->hero->shape->center_y()};
	DC->textBullets.emplace_back(new TextBullet{
		token.spec.text,
		start,
		target,
		bullet_speed,
		bullet_damage,
		bullet_font,
		token.spec.color});
	BulletSound::play_random();
	token.launched = true;
	++next_token;
}

void
CodeLineAttack::draw() const {
	for(const Token &token : tokens) {
		if(token.launched) continue;
		al_draw_text(
			line_font,
			token.spec.color,
			line_center_x + token.offset_x,
			y,
			ALLEGRO_ALIGN_CENTRE,
			token.spec.text.c_str());
	}
}

bool
CodeLineAttack::is_finished() const {
	return next_token >= tokens.size();
}

void
CodeLineAttack::set_horizontal_motion(
	double speed,
	double movement_left,
	double movement_right
) {
	if(movement_left == movement_right && speed == 0) {
		movement_left = line_center_x;
		movement_right = line_center_x;
	}
	if(movement_left > movement_right)
		std::swap(movement_left, movement_right);
	this->horizontal_speed = speed;
	this->movement_left = movement_left;
	this->movement_right = movement_right;
	line_center_x = std::clamp(
		line_center_x,
		this->movement_left,
		this->movement_right);
}

void
CodeLineAttack::set_vertical_motion(
	double speed,
	double movement_top,
	double movement_bottom
) {
	if(movement_top == movement_bottom && speed == 0) {
		movement_top = y;
		movement_bottom = y;
	}
	if(movement_top > movement_bottom)
		std::swap(movement_top, movement_bottom);
	this->vertical_speed = speed;
	this->movement_top = movement_top;
	this->movement_bottom = movement_bottom;
	y = std::clamp(y, this->movement_top, this->movement_bottom);
}

void
CodeLineAttack::set_position(
	double center_x,
	double line_y,
	bool move_motion_bounds
) {
	const double dx = center_x - line_center_x;
	const double dy = line_y - y;
	line_center_x = center_x;
	y = line_y;
	if(move_motion_bounds) {
		movement_left += dx;
		movement_right += dx;
		movement_top += dy;
		movement_bottom += dy;
	}
}

void
CodeLineAttack::constrain_to_area(double width, double height) {
	width = std::max(0.0, width);
	height = std::max(0.0, height);
	const double half_width = std::min(line_width / 2.0, width / 2.0);
	const double min_x = half_width;
	const double max_x = width - half_width;
	const double line_height = al_get_font_line_height(line_font);
	const double max_y = std::max(0.0, height - line_height);

	line_center_x = std::clamp(line_center_x, min_x, max_x);
	movement_left = std::clamp(movement_left, min_x, max_x);
	movement_right = std::clamp(movement_right, min_x, max_x);
	y = std::clamp(y, 0.0, max_y);
	movement_top = std::clamp(movement_top, 0.0, max_y);
	movement_bottom = std::clamp(movement_bottom, 0.0, max_y);
}
