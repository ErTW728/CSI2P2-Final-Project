#include "BulletSpec.h"

BulletSpec::BulletSpec(
	const Point &attack_position,
	EnemyAttackType attack_type,
	EnemyBulletAppearance appearance,
	double speed,
	int damage,
	double radius,
	double direction_radians
) :
	attack_position(attack_position),
	attack_type(attack_type),
	appearance(appearance),
	speed(speed),
	damage(damage),
	radius(radius),
	direction_radians(direction_radians)
{
}
