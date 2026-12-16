#ifndef NORMAL_BULLET_ATTACK_SEQUENCE_H_INCLUDED
#define NORMAL_BULLET_ATTACK_SEQUENCE_H_INCLUDED

#include "../shapes/Point.h"
#include <random>

enum class NormalBulletPattern {
	CYCLE_ALL,
	FLOWER_ONLY,
	BONUS_ONLY,
	SURROUND_ONLY
};

/**
 * @brief Periodically creates ordinary code-text bullet patterns.
 *
 * By default the sequence cycles through a flower burst, a healing bullet,
 * and a surrounding multi-wave ring. Custom levels may lock it to one pattern.
 */
class NormalBulletAttackSequence
{
public:
	NormalBulletAttackSequence(
		double interval_seconds = 6.0,
		double first_delay_seconds = 2.0,
		NormalBulletPattern pattern = NormalBulletPattern::CYCLE_ALL);

	void update();

private:
	Point random_spawn_point(double minimum_hero_distance);
	void spawn_flower();
	void spawn_bonus();
	void start_targeted_ring_burst();
	void update_targeted_ring_burst();
	void spawn_targeted_ring();

	std::mt19937 random_engine;
	int elapsed_frames;
	int interval_frames;
	int next_spawn_frame;
	int next_pattern;
	int targeted_waves_remaining;
	int targeted_wave_interval_frames;
	int next_targeted_wave_frame;
	NormalBulletPattern pattern;
};

#endif
