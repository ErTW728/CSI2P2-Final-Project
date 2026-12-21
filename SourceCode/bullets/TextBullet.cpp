#include "TextBullet.h"
#include "../data/DataCenter.h"
#include "../shapes/Rectangle.h"
#include "../Utils.h"
#include <algorithm>
#include "../ui/SharpTextRedirect.h"
#include <cmath>

TextBullet::TextBullet(
	const std::string &text,
	const Point &start,
	const Point &target,
	double speed,
	int damage,
	ALLEGRO_FONT *font,
	ALLEGRO_COLOR color,
	TextBulletEffect effect,
	TextBulletMovement movement
) :
	text(text),
	vx(0),
	vy(0),
	maximum_speed(std::max(0.0, speed)),
	damage(std::max(0, damage)),
	font(font),
	color(color),
	effect(effect),
	movement(movement),
	random_engine(std::random_device{}()),
	visual_width(0),
	visual_height(0),
	remaining_target_distance(0),
	expire_at_target(false),
	target_reached(false) {
	GAME_ASSERT(font != nullptr, "TextBullet font is null.");
	visual_width = al_get_text_width(font, text.c_str());
	visual_height = al_get_font_line_height(font);
	const double collision_width = std::max(6.0, visual_width * 0.7);
	const double collision_height = std::max(6.0, visual_height * 0.7);
	shape.reset(new Rectangle{
		start.x - collision_width / 2.0,
		start.y - collision_height / 2.0,
		start.x + collision_width / 2.0,
		start.y + collision_height / 2.0});

	const double dx = target.x - start.x;
	const double dy = target.y - start.y;
	const double distance = std::sqrt(dx * dx + dy * dy);
	remaining_target_distance = distance;
	if(distance == 0) {
		vy = speed;
	} else {
		vx = dx / distance * speed;
		vy = dy / distance * speed;
	}
}

void
TextBullet::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(movement == TextBulletMovement::BROWNIAN && DC->FPS > 0) {
		std::uniform_real_distribution<double> acceleration(-180.0, 180.0);
		vx += acceleration(random_engine) / DC->FPS;
		vy += acceleration(random_engine) / DC->FPS;
		const double speed = std::sqrt(vx * vx + vy * vy);
		if(speed > maximum_speed && speed > 0) {
			vx = vx / speed * maximum_speed;
			vy = vy / speed * maximum_speed;
		}
	}
	const double frame_vx = vx / DC->FPS;
	const double frame_vy = vy / DC->FPS;
	if(expire_at_target) {
		const double frame_distance = std::sqrt(
			frame_vx * frame_vx + frame_vy * frame_vy);
		if(frame_distance >= remaining_target_distance) {
			const double ratio = frame_distance > 0
				? remaining_target_distance / frame_distance
				: 0.0;
			shape->update_center_x(shape->center_x() + frame_vx * ratio);
			shape->update_center_y(shape->center_y() + frame_vy * ratio);
			remaining_target_distance = 0;
			target_reached = true;
			return;
		}
		remaining_target_distance -= frame_distance;
	}
	shape->update_center_x(shape->center_x() + frame_vx);
	shape->update_center_y(shape->center_y() + frame_vy);
}

void
TextBullet::draw() {
	al_draw_text(
		font,
		color,
		shape->center_x(),
		shape->center_y() - visual_height / 2.0,
		ALLEGRO_ALIGN_CENTRE,
		text.c_str());
}

bool
TextBullet::is_outside() const {
	if(target_reached) return true;
	DataCenter *DC = DataCenter::get_instance();
	const double margin_x = visual_width / 2.0;
	const double margin_y = visual_height / 2.0;
	return shape->center_x() < -margin_x ||
		shape->center_y() < -margin_y ||
		shape->center_x() > DC->game_field_width + margin_x ||
		shape->center_y() > DC->game_field_height + margin_y;
}
