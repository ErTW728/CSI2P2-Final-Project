#include "AncientMagicAttackSequence.h"
#include "AncientMagicAttack.h"
#include "../data/DataCenter.h"
#include <algorithm>
#include <chrono>
#include <cmath>

AncientMagicAttackSequence::AncientMagicAttackSequence(
	double interval_seconds,
	double first_delay_seconds,
	double radius,
	int san_damage
) :
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	elapsed_frames(0),
	interval_frames(1),
	next_spawn_frame(0),
	radius(std::max(10.0, radius)),
	san_damage(std::max(0, san_damage)) {
	DataCenter *DC = DataCenter::get_instance();
	interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.1, interval_seconds) * DC->FPS)));
	next_spawn_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, first_delay_seconds) * DC->FPS)));
}

void
AncientMagicAttackSequence::update() {
	++elapsed_frames;
	if(elapsed_frames < next_spawn_frame) return;
	spawn_attack();
	next_spawn_frame += interval_frames;
}

void
AncientMagicAttackSequence::spawn_attack() {
	DataCenter *DC = DataCenter::get_instance();
	const double safe_radius = std::min(
		radius,
		std::min(DC->game_field_width, DC->game_field_height) / 2.0);
	std::uniform_real_distribution<double> x_distribution(
		safe_radius,
		std::max(safe_radius, DC->game_field_width - safe_radius));
	std::uniform_real_distribution<double> y_distribution(
		safe_radius,
		std::max(safe_radius, DC->game_field_height - safe_radius));
	DC->ancientMagicAttacks.emplace_back(new AncientMagicAttack{
		Point{x_distribution(random_engine), y_distribution(random_engine)},
		safe_radius,
		san_damage,
		3.0,
		5.0,
		0.5});
}
