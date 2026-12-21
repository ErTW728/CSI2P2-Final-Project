#ifndef BUS_ATTACK_SEQUENCE_H_INCLUDED
#define BUS_ATTACK_SEQUENCE_H_INCLUDED

/** @brief Periodically sends a huge bus across the playfield. */
class BusAttackSequence
{
public:
	BusAttackSequence(
		double interval_seconds,
		double first_delay_seconds,
		double length,
		double width,
		double speed,
		int damage);

	void update();

private:
	void spawn_bus();

	int elapsed_frames;
	int interval_frames;
	int next_spawn_frame;
	double length;
	double width;
	double speed;
	int damage;
};

#endif
