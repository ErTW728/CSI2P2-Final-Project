#ifndef BULLETSPEC_H_INCLUDED
#define BULLETSPEC_H_INCLUDED

#include "../shapes/Point.h"

/**
 * @brief How an enemy bullet chooses its moving direction.
 */
enum class EnemyAttackType {
	AIMED,
	STRAIGHT_DOWN,
	DIRECTION
};

/**
 * @brief Visual style used when drawing an enemy bullet.
 */
enum class EnemyBulletAppearance {
	RED_CIRCLE,
	BLUE_CIRCLE
};

/**
 * @brief Reusable settings for creating enemy bullets.
 * @details This class stores attack data only. The position and velocity of a
 *          bullet that is already flying are stored by EnemyBullet.
 */
class BulletSpec
{
public:
	BulletSpec(
		const Point &attack_position,
		EnemyAttackType attack_type,
		EnemyBulletAppearance appearance,
		double speed,
		int damage,
		double radius,
		double direction_radians = 0.0);

	const Point &get_attack_position() const { return attack_position; }
	EnemyAttackType get_attack_type() const { return attack_type; }
	EnemyBulletAppearance get_appearance() const { return appearance; }
	double get_speed() const { return speed; }
	int get_damage() const { return damage; }
	double get_radius() const { return radius; }
	double get_direction_radians() const { return direction_radians; }

private:
	Point attack_position;
	EnemyAttackType attack_type;
	EnemyBulletAppearance appearance;
	double speed;
	int damage;
	double radius;
	double direction_radians;
};

#endif
