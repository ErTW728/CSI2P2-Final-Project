#ifndef SHARP_TEXT_RENDERER_H_INCLUDED
#define SHARP_TEXT_RENDERER_H_INCLUDED

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

/**
 * @brief Defers logical 800x600 text and redraws it at the display resolution.
 * @details Game objects keep their original coordinates while TTF glyphs are
 *          rasterized at their final on-screen size instead of scaling a
 *          low-resolution bitmap.
 */
class SharpTextRenderer
{
public:
	static void begin_frame(
		double scale,
		double viewport_x,
		double viewport_y,
		double logical_width,
		double logical_height);
	static void clear();
	static void flush();

	static void draw_text(
		ALLEGRO_FONT *font,
		ALLEGRO_COLOR color,
		float x,
		float y,
		int flags,
		const char *text);
	static void draw_textf(
		ALLEGRO_FONT *font,
		ALLEGRO_COLOR color,
		float x,
		float y,
		int flags,
		const char *format,
		...);
};

#endif
