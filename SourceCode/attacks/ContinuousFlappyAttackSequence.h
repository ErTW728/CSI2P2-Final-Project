#ifndef CONTINUOUS_FLAPPY_ATTACK_SEQUENCE_H_INCLUDED
#define CONTINUOUS_FLAPPY_ATTACK_SEQUENCE_H_INCLUDED

#include "FlappyAttackTemplates.h"
#include <cstddef>
#include <random>
#include <vector>

/**
 * @brief Continuously spawns right-to-left Flappy walls at a safe interval.
 */
class ContinuousFlappyAttackSequence
{
public:
	ContinuousFlappyAttackSequence(
		double spawn_interval_seconds,
		double initial_delay_seconds = 1.5,
		std::size_t max_active_attacks = 5);

	void update();

private:
	void spawn_attack();

	std::vector<FlappyAttackTemplate> templates;
	std::mt19937 random_engine;
	int elapsed_frames;
	int spawn_interval_frames;
	int next_spawn_frame;
	std::size_t max_active_attacks;
	double last_gap_position;
};

#endif
