#ifndef BUTTON_H_INCLUDED
#define BUTTON_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <string>

enum class ButtonShape {
	RECTANGLE,
	SLANTED,
	CIRCLE
};

/**
 * @brief Colors used by a Button in each visual state.
 */
struct ButtonColors {
	ButtonColors();

	ALLEGRO_COLOR normal;
	ALLEGRO_COLOR hover;
	ALLEGRO_COLOR pressed;
	ALLEGRO_COLOR disabled;
	ALLEGRO_COLOR border;
	ALLEGRO_COLOR text;
};

/**
 * @brief Reusable UI button with text, font, colors and an optional image.
 * @details Font and bitmap pointers are borrowed. Button does not destroy them.
 */
class Button : public Object
{
public:
	Button(
		const Point &center,
		double width,
		double height,
		ButtonShape button_shape,
		const std::string &text,
		ALLEGRO_FONT *font,
		const ButtonColors &colors = ButtonColors(),
		ALLEGRO_BITMAP *image = nullptr);

	/**
	 * @brief Updates hover, press and click states using DataCenter mouse input.
	 * @return true only on the frame in which the left button is first pressed.
	 */
	bool update();
	void draw() override;

	bool contains(const Point &point) const;
	bool is_hovered() const { return hovered; }
	bool is_pressed() const { return pressed; }
	bool is_clicked() const { return clicked; }
	bool is_enabled() const { return enabled; }

	void set_position(const Point &center);
	void set_size(double width, double height);
	void set_shape(ButtonShape button_shape);
	void set_text(const std::string &text) { this->text = text; }
	void set_font(ALLEGRO_FONT *font) { this->font = font; }
	void set_colors(const ButtonColors &colors) { this->colors = colors; }
	void set_image(ALLEGRO_BITMAP *image) { this->image = image; }
	void set_enabled(bool enabled);
	void set_border_thickness(float thickness) { border_thickness = thickness; }
	void set_image_padding(float padding) { image_padding = padding; }

	Point get_position() const;
	double get_width() const { return width; }
	double get_height() const { return height; }
	ButtonShape get_shape() const { return button_shape; }
	const std::string &get_text() const { return text; }
	ALLEGRO_FONT *get_font() const { return font; }
	ALLEGRO_BITMAP *get_image() const { return image; }
	const ButtonColors &get_colors() const { return colors; }

private:
	void rebuild_collision_shape(const Point &center);
	void draw_background(ALLEGRO_COLOR color) const;
	void draw_image() const;
	void draw_text() const;

	double width;
	double height;
	ButtonShape button_shape;
	std::string text;
	ALLEGRO_FONT *font;
	ButtonColors colors;
	ALLEGRO_BITMAP *image;
	bool enabled;
	bool hovered;
	bool pressed;
	bool clicked;
	float border_thickness;
	float image_padding;
};

#endif
