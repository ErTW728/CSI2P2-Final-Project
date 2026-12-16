#include "Button.h"
#include "../data/DataCenter.h"
#include "../shapes/Circle.h"
#include "../shapes/Rectangle.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>
#include "SharpTextRedirect.h"

ButtonColors::ButtonColors() :
	normal(al_map_rgb(70, 70, 70)),
	hover(al_map_rgb(110, 110, 110)),
	pressed(al_map_rgb(150, 70, 70)),
	disabled(al_map_rgb(45, 45, 45)),
	border(al_map_rgb(255, 255, 255)),
	text(al_map_rgb(255, 255, 255))
{
}

Button::Button(
	const Point &center,
	double width,
	double height,
	ButtonShape button_shape,
	const std::string &text,
	ALLEGRO_FONT *font,
	const ButtonColors &colors,
	ALLEGRO_BITMAP *image
) :
	width(std::max(0.0, width)),
	height(std::max(0.0, height)),
	button_shape(button_shape),
	text(text),
	font(font),
	colors(colors),
	image(image),
	enabled(true),
	hovered(false),
	pressed(false),
	clicked(false),
	border_thickness(2),
	image_padding(6)
{
	rebuild_collision_shape(center);
}

bool
Button::update() {
	if(!enabled) {
		hovered = false;
		pressed = false;
		clicked = false;
		return false;
	}

	DataCenter *DC = DataCenter::get_instance();
	hovered = contains(DC->mouse);
	pressed = hovered && DC->mouse_state[1];
	clicked = hovered && DC->mouse_pressed[1];
	return clicked;
}

void
Button::draw() {
	ALLEGRO_COLOR background = colors.normal;
	if(!enabled)
		background = colors.disabled;
	else if(pressed)
		background = colors.pressed;
	else if(hovered)
		background = colors.hover;

	draw_background(background);
	draw_image();
	draw_text();
}

bool
Button::contains(const Point &point) const {
	return shape && point.overlap(*shape);
}

void
Button::set_position(const Point &center) {
	rebuild_collision_shape(center);
}

void
Button::set_size(double width, double height) {
	const Point center = get_position();
	this->width = std::max(0.0, width);
	this->height = std::max(0.0, height);
	rebuild_collision_shape(center);
}

void
Button::set_shape(ButtonShape button_shape) {
	const Point center = get_position();
	this->button_shape = button_shape;
	rebuild_collision_shape(center);
}

void
Button::set_enabled(bool enabled) {
	this->enabled = enabled;
	if(!enabled) {
		hovered = false;
		pressed = false;
		clicked = false;
	}
}

Point
Button::get_position() const {
	if(!shape) return Point{0, 0};
	return Point{shape->center_x(), shape->center_y()};
}

void
Button::rebuild_collision_shape(const Point &center) {
	if(button_shape == ButtonShape::CIRCLE) {
		const double radius = std::min(width, height) / 2.0;
		shape.reset(new Circle{center.x, center.y, radius});
	} else {
		shape.reset(new Rectangle{
			center.x - width / 2.0,
			center.y - height / 2.0,
			center.x + width / 2.0,
			center.y + height / 2.0});
	}
}

void
Button::draw_background(ALLEGRO_COLOR color) const {
	const double center_x = shape->center_x();
	const double center_y = shape->center_y();

	if(button_shape == ButtonShape::CIRCLE) {
		const double radius = std::min(width, height) / 2.0;
		al_draw_filled_circle(center_x, center_y, radius, color);
		if(border_thickness > 0)
			al_draw_circle(center_x, center_y, radius, colors.border, border_thickness);
	} else {
		const double left = center_x - width / 2.0;
		const double top = center_y - height / 2.0;
		const double right = center_x + width / 2.0;
		const double bottom = center_y + height / 2.0;
		if(button_shape == ButtonShape::SLANTED) {
			const float slant = static_cast<float>(std::min(22.0, width * 0.08));
			const float vertices[] = {
				static_cast<float>(left + slant), static_cast<float>(top),
				static_cast<float>(right), static_cast<float>(top),
				static_cast<float>(right - slant), static_cast<float>(bottom),
				static_cast<float>(left), static_cast<float>(bottom)};
			al_draw_filled_triangle(
				vertices[0], vertices[1],
				vertices[2], vertices[3],
				vertices[4], vertices[5], color);
			al_draw_filled_triangle(
				vertices[0], vertices[1],
				vertices[4], vertices[5],
				vertices[6], vertices[7], color);
			if(border_thickness > 0)
				al_draw_polygon(
					vertices, 4, ALLEGRO_LINE_JOIN_MITER,
					colors.border, border_thickness, 2.0f);
		} else {
			al_draw_filled_rectangle(left, top, right, bottom, color);
			if(border_thickness > 0)
				al_draw_rectangle(
					left, top, right, bottom,
					colors.border, border_thickness);
		}
	}
}

void
Button::draw_image() const {
	if(!image) return;

	const double available_width = std::max(0.0, width - image_padding * 2.0);
	const double available_height = std::max(0.0, height - image_padding * 2.0);
	const double source_width = al_get_bitmap_width(image);
	const double source_height = al_get_bitmap_height(image);
	if(available_width <= 0 || available_height <= 0 ||
		source_width <= 0 || source_height <= 0)
		return;

	const double scale = std::min(
		available_width / source_width,
		available_height / source_height);
	const double draw_width = source_width * scale;
	const double draw_height = source_height * scale;
	al_draw_scaled_bitmap(
		image,
		0, 0, source_width, source_height,
		shape->center_x() - draw_width / 2.0,
		shape->center_y() - draw_height / 2.0,
		draw_width, draw_height,
		0);
}

void
Button::draw_text() const {
	if(!font || text.empty()) return;
	const float text_y = static_cast<float>(
		shape->center_y() - al_get_font_line_height(font) / 2.0);
	al_draw_text(
		font,
		colors.text,
		shape->center_x(),
		text_y,
		ALLEGRO_ALIGN_CENTRE,
		text.c_str());
}
