#include "SharpTextRenderer.h"
#include "../data/FontCenter.h"
#include <allegro5/allegro.h>
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

namespace {
	struct TextCommand {
		ALLEGRO_FONT *font;
		ALLEGRO_COLOR color;
		float x;
		float y;
		int flags;
		std::string text;
	};

	std::vector<TextCommand> commands;
	bool active = false;
	double display_scale = 1.0;
	double display_viewport_x = 0.0;
	double display_viewport_y = 0.0;
	double display_logical_width = 0.0;
	double display_logical_height = 0.0;
}

void
SharpTextRenderer::begin_frame(
	double scale,
	double viewport_x,
	double viewport_y,
	double logical_width,
	double logical_height
) {
	commands.clear();
	display_scale = std::max(0.01, scale);
	display_viewport_x = viewport_x;
	display_viewport_y = viewport_y;
	display_logical_width = logical_width;
	display_logical_height = logical_height;
	active = true;
}

void
SharpTextRenderer::clear() {
	commands.clear();
}

void
SharpTextRenderer::draw_text(
	ALLEGRO_FONT *font,
	ALLEGRO_COLOR color,
	float x,
	float y,
	int flags,
	const char *text
) {
	if(!active) {
		al_draw_text(font, color, x, y, flags, text ? text : "");
		return;
	}
	commands.push_back(TextCommand{
		font, color, x, y, flags, text ? text : ""});
}

void
SharpTextRenderer::draw_textf(
	ALLEGRO_FONT *font,
	ALLEGRO_COLOR color,
	float x,
	float y,
	int flags,
	const char *format,
	...
) {
	if(!format) return;
	va_list arguments;
	va_start(arguments, format);
	va_list copied_arguments;
	va_copy(copied_arguments, arguments);
	const int required = std::vsnprintf(nullptr, 0, format, copied_arguments);
	va_end(copied_arguments);
	if(required < 0) {
		va_end(arguments);
		return;
	}
	std::vector<char> buffer(static_cast<std::size_t>(required) + 1);
	std::vsnprintf(buffer.data(), buffer.size(), format, arguments);
	va_end(arguments);
	draw_text(font, color, x, y, flags, buffer.data());
}

void
SharpTextRenderer::flush() {
	if(!active) return;
	active = false;

	int old_clip_x = 0;
	int old_clip_y = 0;
	int old_clip_width = 0;
	int old_clip_height = 0;
	al_get_clipping_rectangle(
		&old_clip_x, &old_clip_y, &old_clip_width, &old_clip_height);
	ALLEGRO_TRANSFORM old_transform;
	al_copy_transform(&old_transform, al_get_current_transform());
	ALLEGRO_TRANSFORM identity;
	al_identity_transform(&identity);
	al_use_transform(&identity);

	al_set_clipping_rectangle(
		static_cast<int>(display_viewport_x),
		static_cast<int>(display_viewport_y),
		static_cast<int>(display_logical_width * display_scale),
		static_cast<int>(display_logical_height * display_scale));
	int old_blend_operation = 0;
	int old_blend_source = 0;
	int old_blend_destination = 0;
	al_get_blender(
		&old_blend_operation,
		&old_blend_source,
		&old_blend_destination);
	// Text commands can carry a varying alpha (for example narration fades).
	// Set the blender explicitly so later rendering code cannot leave the text
	// layer in an opaque copy mode.
	al_set_blender(ALLEGRO_ADD, ALLEGRO_ALPHA, ALLEGRO_INVERSE_ALPHA);
	FontCenter *FC = FontCenter::get_instance();
	for(const auto &command : commands) {
		ALLEGRO_FONT *font = FC->get_scaled_font(
			command.font, display_scale);
		al_draw_text(
			font,
			command.color,
			// Snap the final position to physical pixels. Fractional positions make
			// small Traditional Chinese glyph strokes look soft after scaling.
			static_cast<float>(std::round(
				display_viewport_x + command.x * display_scale)),
			static_cast<float>(std::round(
				display_viewport_y + command.y * display_scale)),
			command.flags,
			command.text.c_str());
	}
	al_set_blender(
		old_blend_operation,
		old_blend_source,
		old_blend_destination);

	al_set_clipping_rectangle(
		old_clip_x, old_clip_y, old_clip_width, old_clip_height);
	al_use_transform(&old_transform);
	commands.clear();
}
