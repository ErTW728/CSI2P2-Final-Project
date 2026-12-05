#include "BouncingCatAttack.h"
#include "../data/DataCenter.h"
#include "../data/GIFCenter.h"
#include "../shapes/Rectangle.h"
#include "../Utils.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <allegro5/allegro.h>

namespace
{
	constexpr double pi = 3.14159265358979323846;
}

BouncingCatAttack::BouncingCatAttack(
	const std::string &gif_path,
	double size,
	double speed,
	double angular_speed_degrees,
	int damage,
	int damage_cooldown_frames
) :
	animation(nullptr),
	position(0.0, 0.0),
	velocity(0.0, 0.0),
	size(std::max(10.0, size)),
	angle_radians(0.0),
	angular_speed_radians(angular_speed_degrees * pi / 180.0),
	damage(std::max(0, damage)),
	damage_cooldown_frames(std::max(0, damage_cooldown_frames)),
	damage_counter(0) {
	animation = GIFCenter::get_instance()->get(gif_path);
	GAME_ASSERT(animation != nullptr, "Bouncing cat GIF is null.");

	DataCenter *DC = DataCenter::get_instance();
	std::mt19937 random_engine(std::random_device{}());
	const double half_size = this->size / 2.0;
	std::uniform_real_distribution<double> x_distribution(
		half_size,
		std::max(half_size, DC->game_field_width - half_size));
	std::uniform_real_distribution<double> y_distribution(
		half_size,
		std::max(half_size, DC->game_field_height - half_size));
	std::uniform_real_distribution<double> direction_distribution(0.0, 2.0 * pi);
	std::uniform_int_distribution<int> spin_direction(0, 1);

	position = Point{x_distribution(random_engine), y_distribution(random_engine)};
	const double direction = direction_distribution(random_engine);
	velocity = Point{
		std::cos(direction) * std::max(0.0, speed),
		std::sin(direction) * std::max(0.0, speed)};
	if(spin_direction(random_engine) == 0)
		angular_speed_radians = -std::abs(angular_speed_radians);
	else
		angular_speed_radians = std::abs(angular_speed_radians);
	rebuild_hitbox();
}

void
BouncingCatAttack::update(
	double fps,
	double field_width,
	double field_height
) {
	if(damage_counter > 0) --damage_counter;
	if(fps <= 0) return;

	position.x += velocity.x / fps;
	position.y += velocity.y / fps;
	angle_radians = std::fmod(
		angle_radians + angular_speed_radians / fps,
		2.0 * pi);

	const double half_size = size / 2.0;
	if(position.x - half_size <= 0.0) {
		position.x = half_size;
		velocity.x = std::abs(velocity.x);
	} else if(position.x + half_size >= field_width) {
		position.x = field_width - half_size;
		velocity.x = -std::abs(velocity.x);
	}
	if(position.y - half_size <= 0.0) {
		position.y = half_size;
		velocity.y = std::abs(velocity.y);
	} else if(position.y + half_size >= field_height) {
		position.y = field_height - half_size;
		velocity.y = -std::abs(velocity.y);
	}
	rebuild_hitbox();
}

void
BouncingCatAttack::draw() {
	ALLEGRO_BITMAP *frame = algif_get_bitmap(animation, al_get_time());
	if(!frame) return;
	const double frame_width = al_get_bitmap_width(frame);
	const double frame_height = al_get_bitmap_height(frame);
	if(frame_width <= 0 || frame_height <= 0) return;
	al_draw_scaled_rotated_bitmap(
		frame,
		frame_width / 2.0,
		frame_height / 2.0,
		position.x,
		position.y,
		size / frame_width,
		size / frame_height,
		angle_radians,
		0);
}

bool
BouncingCatAttack::hits(const Shape &target) const {
	return shape && shape->overlap(target);
}

void
BouncingCatAttack::register_damage() {
	damage_counter = damage_cooldown_frames;
}

double
BouncingCatAttack::get_angle_degrees() const {
	return angle_radians * 180.0 / pi;
}

void
BouncingCatAttack::rebuild_hitbox() {
	const double hitbox_size = size * 0.72;
	shape.reset(new Rectangle{
		position.x - hitbox_size / 2.0,
		position.y - hitbox_size / 2.0,
		position.x + hitbox_size / 2.0,
		position.y + hitbox_size / 2.0});
}
