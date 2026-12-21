#ifndef SWEEP_ATTACK_SEQUENCE_H_INCLUDED
#define SWEEP_ATTACK_SEQUENCE_H_INCLUDED

#include "../shapes/Point.h"
#include <random>

/**
 * @brief Fires a continuous, non-tracking sweep from a random map edge.
 * @details Every wave chooses one edge point and rotates its firing direction
 *          through a fixed inward-facing arc. Each bullet keeps the direction
 *          it had when it was created.
 */
class SweepAttackSequence
{
public:
	SweepAttackSequence(
		double wave_interval_seconds = 9.0,
		double first_delay_seconds = 4.0,
		double sweep_duration_seconds = 3.0,
		double shot_interval_seconds = 0.14,
		double bullet_speed = 155.0,
		int damage = 7,
		double sweep_arc_degrees = 110.0);

	void update();
	void draw() const;

private:
	void start_wave();
	void fire_bullet();
	double current_angle() const;

	std::mt19937 random_engine;
	int elapsed_frames;
	int next_wave_frame;
	int wave_interval_frames;
	int sweep_duration_frames;
	int shot_interval_frames;
	int wave_elapsed_frames;
	int next_shot_frame;
	int shot_count;
	double bullet_speed;
	int damage;
	double arc_radians;
	double center_angle;
	bool reverse_sweep;
	bool active;
	Point source;
};

#endif
