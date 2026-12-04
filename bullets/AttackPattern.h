#ifndef ATTACKPATTERN_H_INCLUDED
#define ATTACKPATTERN_H_INCLUDED

#include "BulletSpec.h"
#include <vector>

class EnemyBullet;

enum class AttackPatternType {
	AIMED,
	SPREAD,
	CIRCLE
};

/**
 * @brief Controls when and in which directions a group of bullets is fired.
 */
class AttackPattern
{
public:
	AttackPattern(
		AttackPatternType type,
		const BulletSpec &bullet_spec,
		int interval_frames,
		int bullet_count = 1,
		double spread_degrees = 60.0);

	/**
	 * @brief Counts down and fires into output when the interval reaches zero.
	 * @return true if bullets were created during this update.
	 */
	bool update(const Point &target, std::vector<EnemyBullet*> &output);
	bool update(
		const Point &attack_position,
		const Point &target,
		std::vector<EnemyBullet*> &output);
	void fire(const Point &target, std::vector<EnemyBullet*> &output) const;
	void fire(
		const Point &attack_position,
		const Point &target,
		std::vector<EnemyBullet*> &output) const;
	void reset() { counter = 0; }
	void set_type(AttackPatternType type) { this->type = type; reset(); }

	AttackPatternType get_type() const { return type; }
	int get_interval_frames() const { return interval_frames; }
	int get_bullet_count() const { return bullet_count; }
	double get_spread_degrees() const { return spread_degrees; }

private:
	BulletSpec directional_spec(
		const Point &attack_position,
		double angle_radians) const;

	AttackPatternType type;
	BulletSpec bullet_spec;
	int interval_frames;
	int bullet_count;
	double spread_degrees;
	int counter;
};

#endif
