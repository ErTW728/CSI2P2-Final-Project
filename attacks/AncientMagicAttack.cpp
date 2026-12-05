#include "AncientMagicAttack.h"
#include "../data/DataCenter.h"
#include "../shapes/Circle.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_primitives.h>

AncientMagicAttack::AncientMagicAttack(
	const Point &position,
	double radius,
	int san_damage,
	double warning_seconds,
	double lifetime_seconds,
	double damage_interval_seconds
) :
	position(position),
	radius(std::max(10.0, radius)),
	san_damage(std::max(0, san_damage)),
	elapsed_frames(0),
	warning_frames(0),
	lifetime_frames(1),
	damage_interval_frames(1),
	damage_cooldown_frames(0) {
	DataCenter *DC = DataCenter::get_instance();
	warning_frames = std::max(0, static_cast<int>(std::round(
		std::max(0.0, warning_seconds) * DC->FPS)));
	lifetime_frames = std::max(warning_frames + 1,
		static_cast<int>(std::round(
			std::max(warning_seconds, lifetime_seconds) * DC->FPS)));
	damage_interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.01, damage_interval_seconds) * DC->FPS)));
	shape.reset(new Circle{position.x, position.y, this->radius});
}

void
AncientMagicAttack::update() {
	++elapsed_frames;
	if(damage_cooldown_frames > 0) --damage_cooldown_frames;
}

void
AncientMagicAttack::draw() {
	if(is_active()) {
		al_draw_filled_circle(
			position.x,
			position.y,
			radius,
			al_map_rgba(255, 20, 20, 42));
		al_draw_circle(
			position.x,
			position.y,
			radius,
			al_map_rgba(255, 30, 30, 165),
			6.0f);
		al_draw_circle(
			position.x,
			position.y,
			radius * 0.78,
			al_map_rgba(255, 80, 80, 120),
			3.0f);
	} else {
		DataCenter *DC = DataCenter::get_instance();
		const int flash_cycle_frames = std::max(1, static_cast<int>(DC->FPS));
		const bool flash_on =
			(elapsed_frames % flash_cycle_frames) < flash_cycle_frames / 2;
		if(!flash_on) return;
		al_draw_circle(
			position.x,
			position.y,
			radius,
			al_map_rgba(255, 45, 45, 145),
			4.0f);
	}
}

bool
AncientMagicAttack::hits(const Shape &target) const {
	return shape && shape->overlap(target);
}

bool
AncientMagicAttack::is_active() const {
	return elapsed_frames >= warning_frames &&
		elapsed_frames < lifetime_frames;
}

bool
AncientMagicAttack::is_finished() const {
	return elapsed_frames >= lifetime_frames;
}

bool
AncientMagicAttack::can_damage() const {
	return is_active() && damage_cooldown_frames == 0;
}

void
AncientMagicAttack::register_damage() {
	damage_cooldown_frames = damage_interval_frames;
}
