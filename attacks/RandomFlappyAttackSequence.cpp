#include "RandomFlappyAttackSequence.h"
#include "FlappyAttack.h"
#include "../data/DataCenter.h"
#include <algorithm>
#include <chrono>
#include <cmath>

RandomFlappyAttackSequence::RandomFlappyAttackSequence(
	int attack_count,
	double level_duration_seconds
) :
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	elapsed_frames(0),
	next_attack(0) {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<FlappyAttackTemplate> candidates = FlappyAttackTemplates::all();
	std::shuffle(candidates.begin(), candidates.end(), random_engine);
	attack_count = std::clamp(
		attack_count,
		0,
		static_cast<int>(candidates.size()));
	selected_templates.assign(
		candidates.begin(),
		candidates.begin() + attack_count);

	const int duration_frames = std::max(1, static_cast<int>(
		std::round(std::max(0.0, level_duration_seconds) * DC->FPS)));
	for(int i = 0; i < attack_count; ++i)
		spawn_frames.push_back((i + 1) * duration_frames / (attack_count + 1));
}

void
RandomFlappyAttackSequence::update() {
	++elapsed_frames;
	while(next_attack < selected_templates.size() &&
		elapsed_frames >= spawn_frames[next_attack])
		spawn_next_attack();
}

void
RandomFlappyAttackSequence::spawn_next_attack() {
	DataCenter *DC = DataCenter::get_instance();
	std::uniform_real_distribution<double> transverse_distribution(0.30, 0.70);
	std::unique_ptr<FlappyAttack> attack = FlappyAttackTemplates::create(
		selected_templates[next_attack],
		transverse_distribution(random_engine));
	DC->flappyAttacks.emplace_back(attack.release());
	++next_attack;
}
