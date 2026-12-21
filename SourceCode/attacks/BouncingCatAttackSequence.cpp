#include "BouncingCatAttackSequence.h"
#include "BouncingCatAttack.h"
#include "../data/DataCenter.h"
#include <algorithm>
#include <cmath>

BouncingCatAttackSequence::BouncingCatAttackSequence(
	double interval_seconds,
	double first_delay_seconds,
	std::size_t max_active_cats
) :
	elapsed_frames(0),
	interval_frames(1),
	next_spawn_frame(0),
	max_active_cats(std::max<std::size_t>(1, max_active_cats))
{
	DataCenter *DC = DataCenter::get_instance();
	interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.3, interval_seconds) * DC->FPS)));
	next_spawn_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, first_delay_seconds) * DC->FPS)));
}

void
BouncingCatAttackSequence::update() {
	++elapsed_frames;
	if(elapsed_frames < next_spawn_frame) return;
	if(DataCenter::get_instance()->catAttacks.size() < max_active_cats)
		spawn_cat();
	next_spawn_frame += interval_frames;
}

void
BouncingCatAttackSequence::spawn_cat() {
	DataCenter::get_instance()->catAttacks.emplace_back(
		new BouncingCatAttack{
			BouncingCatAttack::default_image_path,
			80.0, 165.0, 270.0, 45, 60});
}
