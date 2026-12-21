#include "ImposterAttack.h"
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

	double normalize_angle(double angle) {
		while(angle > pi) angle -= 2.0 * pi;
		while(angle < -pi) angle += 2.0 * pi;
		return angle;
	}

	std::mt19937 &imposter_random_engine() {
		static std::mt19937 engine(static_cast<unsigned int>(
			std::chrono::high_resolution_clock::now()
				.time_since_epoch().count()));
		return engine;
	}
}

ImposterAttack::ImposterAttack(
	const std::string &image_path,
	double width,
	double height,
	double speed,
	double turn_rate_degrees,
	int damage,
	int damage_cooldown_frames
) :
	image(nullptr),
	position(0.0, 0.0),
	velocity(0.0, 0.0),
	width(std::max(20.0, width)),
	height(std::max(20.0, height)),
	speed(std::max(1.0, speed)),
	turn_rate_radians(std::max(1.0, turn_rate_degrees) * pi / 180.0),
	damage(std::max(0, damage)),
	damage_cooldown_frames(std::max(0, damage_cooldown_frames)),
	damage_counter(0) {
	image = ImageCenter::get_instance()->get(image_path);
	GAME_ASSERT(image != nullptr, "Imposter attack image is null.");

	DataCenter *DC = DataCenter::get_instance();
	std::mt19937 &engine = imposter_random_engine();
	std::uniform_int_distribution<int> edge_distribution(0, 3);
	std::uniform_real_distribution<double> x_distribution(
		this->width / 2.0,
		DC->game_field_width - this->width / 2.0);
	std::uniform_real_distribution<double> y_distribution(
		this->height / 2.0,
		DC->game_field_height - this->height / 2.0);
	const int edge = edge_distribution(engine);
	if(edge == 0)
		position = Point{-this->width / 2.0, y_distribution(engine)};
	else if(edge == 1)
		position = Point{
			DC->game_field_width + this->width / 2.0,
			y_distribution(engine)};
	else if(edge == 2)
		position = Point{x_distribution(engine), -this->height / 2.0};
	else
		position = Point{
			x_distribution(engine),
			DC->game_field_height + this->height / 2.0};

	const double center_x = DC->game_field_width / 2.0;
	const double center_y = DC->game_field_height / 2.0;
	const double initial_angle = std::atan2(
		center_y - position.y,
		center_x - position.x);
	velocity = Point{
		std::cos(initial_angle) * this->speed,
		std::sin(initial_angle) * this->speed};
	rebuild_hitbox();
}

void
ImposterAttack::update(
	double fps,
	const Point &target,
	double field_width,
	double field_height
) {
	if(damage_counter > 0) --damage_counter;
	if(fps <= 0) return;

	const double current_angle = std::atan2(velocity.y, velocity.x);
	const double desired_angle = std::atan2(
		target.y - position.y,
		target.x - position.x);
	const double maximum_turn = turn_rate_radians / fps;
	const double turn = std::clamp(
		normalize_angle(desired_angle - current_angle),
		-maximum_turn,
		maximum_turn);
	const double next_angle = current_angle + turn;
	velocity = Point{
		std::cos(next_angle) * speed,
		std::sin(next_angle) * speed};
	position.x += velocity.x / fps;
	position.y += velocity.y / fps;

	// Keep the chaser close enough to turn back toward the player.
	position.x = std::clamp(position.x, -width, field_width + width);
	position.y = std::clamp(position.y, -height, field_height + height);
	rebuild_hitbox();
}

void
ImposterAttack::draw() {
	if(!image) return;
	const double image_width = al_get_bitmap_width(image);
	const double image_height = al_get_bitmap_height(image);
	if(image_width <= 0 || image_height <= 0) return;
	const int flags = velocity.x < 0 ? ALLEGRO_FLIP_HORIZONTAL : 0;
	al_draw_scaled_bitmap(
		image,
		0.0,
		0.0,
		image_width,
		image_height,
		position.x - width / 2.0,
		position.y - height / 2.0,
		width,
		height,
		flags);
}

bool
ImposterAttack::hits(const Shape &target) const {
	return shape && shape->overlap(target);
}

void
ImposterAttack::register_damage() {
	damage_counter = damage_cooldown_frames;
}

void
ImposterAttack::rebuild_hitbox() {
	const double hitbox_width = width * 0.68;
	const double hitbox_height = height * 0.76;
	shape.reset(new Rectangle{
		position.x - hitbox_width / 2.0,
		position.y - hitbox_height / 2.0,
		position.x + hitbox_width / 2.0,
		position.y + hitbox_height / 2.0});
}
