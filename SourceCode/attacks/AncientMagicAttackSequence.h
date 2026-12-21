#ifndef ANCIENT_MAGIC_ATTACK_SEQUENCE_H_INCLUDED
#define ANCIENT_MAGIC_ATTACK_SEQUENCE_H_INCLUDED

#include <random>

/** @brief Periodically creates unstable ancient-magic danger zones. */
class AncientMagicAttackSequence
{
public:
	AncientMagicAttackSequence(
		double interval_seconds,
		double first_delay_seconds,
		double radius,
		int san_damage);

	void update();

private:
	void spawn_attack();

	std::mt19937 random_engine;
	int elapsed_frames;
	int interval_frames;
	int next_spawn_frame;
	double radius;
	int san_damage;
};

#endif
