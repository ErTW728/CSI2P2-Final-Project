#include "ContinuousFlappyAttackSequence.h"
#include "FlappyAttack.h"
#include "../data/DataCenter.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>

ContinuousFlappyAttackSequence::ContinuousFlappyAttackSequence(
	double spawn_interval_seconds,
	double initial_delay_seconds,
	std::size_t max_active_attacks
) :
	templates{
		FlappyAttackTemplate::VERTICAL_CENTER,
		FlappyAttackTemplate::GAP_HIGH,
		FlappyAttackTemplate::GAP_LOW,
		FlappyAttackTemplate::SLANT_FORWARD,
		FlappyAttackTemplate::SLANT_BACKWARD,
		FlappyAttackTemplate::FAST_NARROW,
		FlappyAttackTemplate::SLOW_WIDE,
		FlappyAttackTemplate::TOP_DOWN,
		FlappyAttackTemplate::BOTTOM_UP},
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	elapsed_frames(0),
	spawn_interval_frames(1),
	next_spawn_frame(0),
	max_active_attacks(std::max<std::size_t>(1, max_active_attacks)),
	last_gap_position(0.5) {
	DataCenter *DC = DataCenter::get_instance();
	spawn_interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.05, spawn_interval_seconds) * DC->FPS)));
	next_spawn_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, initial_delay_seconds) * DC->FPS)));
}

void
ContinuousFlappyAttackSequence::update() {
	++elapsed_frames;
	if(elapsed_frames < next_spawn_frame) return;

	DataCenter *DC = DataCenter::get_instance();
	if(DC->flappyAttacks.size() < max_active_attacks)
		spawn_attack();
	next_spawn_frame = elapsed_frames + spawn_interval_frames;
}

void
ContinuousFlappyAttackSequence::spawn_attack() {
	DataCenter *DC = DataCenter::get_instance();
	std::uniform_int_distribution<std::size_t> template_distribution(
		0,
		templates.size() - 1);
	std::uniform_real_distribution<double> gap_change(-0.16, 0.16);
	last_gap_position = std::clamp(
		last_gap_position + gap_change(random_engine),
		0.30,
		0.70);

	std::unique_ptr<FlappyAttack> attack = FlappyAttackTemplates::create(
		templates[template_distribution(random_engine)],
		last_gap_position);
	DC->flappyAttacks.emplace_back(attack.release());
}
