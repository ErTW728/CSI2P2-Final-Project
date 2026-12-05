#ifndef RANDOM_FLAPPY_ATTACK_SEQUENCE_H_INCLUDED
#define RANDOM_FLAPPY_ATTACK_SEQUENCE_H_INCLUDED

#include "FlappyAttackTemplates.h"
#include <random>
#include <vector>

/**
 * @brief Picks unique Flappy presets and spawns them across a level.
 */
class RandomFlappyAttackSequence
{
public:
	RandomFlappyAttackSequence(
		int attack_count,
		double level_duration_seconds);

	void update();
	const std::vector<FlappyAttackTemplate> &get_selected_templates() const {
		return selected_templates;
	}

private:
	void spawn_next_attack();

	std::vector<FlappyAttackTemplate> selected_templates;
	std::vector<int> spawn_frames;
	std::mt19937 random_engine;
	int elapsed_frames;
	size_t next_attack;
};

#endif
