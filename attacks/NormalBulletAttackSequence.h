#ifndef NORMAL_BULLET_ATTACK_SEQUENCE_H_INCLUDED
#define NORMAL_BULLET_ATTACK_SEQUENCE_H_INCLUDED

#include "../shapes/Point.h"
#include <random>

/**
 * @brief Periodically creates ordinary code-text bullet patterns.
 *
 * The sequence alternates between a circular flower burst and a single
 * healing bullet that wanders with Brownian motion.
 */
class NormalBulletAttackSequence
{
public:
	NormalBulletAttackSequence(
		double interval_seconds = 6.0,
		double first_delay_seconds = 2.0);

	void update();

private:
	Point random_spawn_point(double minimum_hero_distance);
	void spawn_flower();
	void spawn_bonus();

	std::mt19937 random_engine;
	int elapsed_frames;
	int interval_frames;
	int next_spawn_frame;
	bool spawn_bonus_next;
};

#endif
