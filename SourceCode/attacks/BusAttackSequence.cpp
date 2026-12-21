#include "BusAttackSequence.h"
#include "BusAttack.h"
#include "../data/DataCenter.h"
#include <algorithm>
#include <cmath>

BusAttackSequence::BusAttackSequence(
	double interval_seconds,
	double first_delay_seconds,
	double length,
	double width,
	double speed,
	int damage
) :
	elapsed_frames(0),
	interval_frames(1),
	next_spawn_frame(0),
	length(std::max(40.0, length)),
	width(std::max(20.0, width)),
	speed(std::max(1.0, speed)),
	damage(std::max(0, damage)) {
	DataCenter *DC = DataCenter::get_instance();
	interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.1, interval_seconds) * DC->FPS)));
	next_spawn_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, first_delay_seconds) * DC->FPS)));
}

void
BusAttackSequence::update() {
	++elapsed_frames;
	if(elapsed_frames < next_spawn_frame) return;
	spawn_bus();
	next_spawn_frame += interval_frames;
}

void
BusAttackSequence::spawn_bus() {
	DataCenter::get_instance()->busAttacks.emplace_back(new BusAttack{
		BusAttack::default_image_path,
		length,
		width,
		speed,
		damage});
}
