#include "BusAttack.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Rectangle.h"
#include "../Utils.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <random>
#include <allegro5/allegro.h>

namespace
{
	constexpr double pi = 3.14159265358979323846;

	std::mt19937 &bus_random_engine() {
		static std::mt19937 engine(static_cast<unsigned int>(
			std::chrono::high_resolution_clock::now()
				.time_since_epoch().count()));
		return engine;
	}
}

BusAttack::BusAttack(
	const std::string &image_path,
	double length,
	double width,
	double speed,
	int damage
) :
	image(nullptr),
	position(0.0, 0.0),
	velocity(0.0, 0.0),
	length(std::max(40.0, length)),
	width(std::max(20.0, width)),
	angle_radians(0.0),
	cruise_speed(std::max(1.0, speed)),
	acceleration(std::max(1.0, speed) * 1.2),
	field_width(0.0),
	damage(std::max(0, damage)),
	has_damaged(false) {
	image = ImageCenter::get_instance()->get(image_path);
	GAME_ASSERT(image != nullptr, "Bus attack image is null.");

	DataCenter *DC = DataCenter::get_instance();
	field_width = DC->game_field_width;
	std::uniform_int_distribution<int> side_distribution(0, 1);
	std::uniform_real_distribution<double> y_distribution(
		this->width / 2.0,
		std::max(this->width / 2.0,
			DC->game_field_height - this->width / 2.0));
	std::mt19937 &random_engine = bus_random_engine();
	const bool moving_right = side_distribution(random_engine) == 0;
	const double approach_distance = this->width * 0.75;
	position.x = moving_right
		? -this->length / 2.0 - approach_distance
		: DC->game_field_width + this->length / 2.0 + approach_distance;
	position.y = y_distribution(random_engine);
	const double approach_speed = cruise_speed * 0.3;
	velocity.x = moving_right
		? approach_speed
		: -approach_speed;
	angle_radians = moving_right ? pi / 2.0 : -pi / 2.0;
	rebuild_hitbox();
}

void
BusAttack::update(double fps) {
	if(fps <= 0) return;
	const bool moving_right = velocity.x > 0;
	const bool nose_is_visible = moving_right
		? position.x + length / 2.0 >= 0.0
		: position.x - length / 2.0 <= field_width;
	if(nose_is_visible) {
		const double next_speed = std::min(
			cruise_speed,
			std::abs(velocity.x) + acceleration / fps);
		velocity.x = moving_right ? next_speed : -next_speed;
	}
	position.x += velocity.x / fps;
	rebuild_hitbox();
}

void
BusAttack::draw() {
	if(!image) return;
	const double image_width = al_get_bitmap_width(image);
	const double image_height = al_get_bitmap_height(image);
	if(image_width <= 0 || image_height <= 0) return;
	al_draw_scaled_rotated_bitmap(
		image,
		image_width / 2.0,
		image_height / 2.0,
		position.x,
		position.y,
		width / image_width,
		length / image_height,
		angle_radians,
		0);
}

bool
BusAttack::hits(const Shape &target) const {
	return shape && shape->overlap(target);
}

bool
BusAttack::is_outside(double field_width) const {
	if(velocity.x > 0)
		return position.x - length / 2.0 > field_width;
	return position.x + length / 2.0 < 0.0;
}

void
BusAttack::rebuild_hitbox() {
	constexpr double hitbox_scale = 0.92;
	const double hitbox_length = length * hitbox_scale;
	const double hitbox_width = width * hitbox_scale;
	shape.reset(new Rectangle{
		position.x - hitbox_length / 2.0,
		position.y - hitbox_width / 2.0,
		position.x + hitbox_length / 2.0,
		position.y + hitbox_width / 2.0});
}
