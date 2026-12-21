#ifndef IMPOSTER_ATTACK_SEQUENCE_H_INCLUDED
#define IMPOSTER_ATTACK_SEQUENCE_H_INCLUDED

/** @brief Spawns one persistent Imposter after a delay. */
class ImposterAttackSequence
{
public:
	ImposterAttackSequence(
		double first_delay_seconds,
		double width,
		double height,
		double speed,
		double turn_rate_degrees,
		int damage);

	void update();

private:
	int elapsed_frames;
	int spawn_frame;
	double width;
	double height;
	double speed;
	double turn_rate_degrees;
	int damage;
	bool spawned;
};

#endif
