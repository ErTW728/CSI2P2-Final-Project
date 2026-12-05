#include "ImposterAttackSequence.h"
#include "ImposterAttack.h"
#include "../data/DataCenter.h"
#include <algorithm>
#include <cmath>

ImposterAttackSequence::ImposterAttackSequence(
	double first_delay_seconds,
	double width,
	double height,
	double speed,
	double turn_rate_degrees,
	int damage
) :
	elapsed_frames(0),
	spawn_frame(0),
	width(std::max(20.0, width)),
	height(std::max(20.0, height)),
	speed(std::max(1.0, speed)),
	turn_rate_degrees(std::max(1.0, turn_rate_degrees)),
	damage(std::max(0, damage)),
	spawned(false) {
	DataCenter *DC = DataCenter::get_instance();
	spawn_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, first_delay_seconds) * DC->FPS)));
}

void
ImposterAttackSequence::update() {
	if(spawned) return;
	++elapsed_frames;
	if(elapsed_frames < spawn_frame) return;
	DataCenter::get_instance()->imposterAttacks.emplace_back(
		new ImposterAttack{
			ImposterAttack::default_image_path,
			width,
			height,
			speed,
			turn_rate_degrees,
			damage,
			90});
	spawned = true;
}
