#ifndef BOUNCING_CAT_ATTACK_SEQUENCE_H_INCLUDED
#define BOUNCING_CAT_ATTACK_SEQUENCE_H_INCLUDED

#include <cstddef>

/** @brief Periodically spawns bouncing cat hazards for custom levels. */
class BouncingCatAttackSequence
{
public:
	BouncingCatAttackSequence(
		double interval_seconds,
		double first_delay_seconds = 1.0,
		std::size_t max_active_cats = 4);

	void update();

private:
	void spawn_cat();
	int elapsed_frames;
	int interval_frames;
	int next_spawn_frame;
	std::size_t max_active_cats;
};

#endif
