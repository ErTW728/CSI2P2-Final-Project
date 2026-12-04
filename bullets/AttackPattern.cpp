#include "AttackPattern.h"
#include "EnemyBullet.h"
#include <algorithm>
#include <cmath>

namespace {
	constexpr double pi = 3.14159265358979323846;
}

AttackPattern::AttackPattern(
	AttackPatternType type,
	const BulletSpec &bullet_spec,
	int interval_frames,
	int bullet_count,
	double spread_degrees
) :
	type(type),
	bullet_spec(bullet_spec),
	interval_frames(std::max(1, interval_frames)),
	bullet_count(std::max(1, bullet_count)),
	spread_degrees(std::max(0.0, spread_degrees)),
	counter(0)
{
}

bool
AttackPattern::update(const Point &target, std::vector<EnemyBullet*> &output) {
	return update(bullet_spec.get_attack_position(), target, output);
}

bool
AttackPattern::update(
	const Point &attack_position,
	const Point &target,
	std::vector<EnemyBullet*> &output
) {
	if(counter > 0) {
		--counter;
		return false;
	}

	fire(attack_position, target, output);
	counter = interval_frames;
	return true;
}

void
AttackPattern::fire(const Point &target, std::vector<EnemyBullet*> &output) const {
	fire(bullet_spec.get_attack_position(), target, output);
}

void
AttackPattern::fire(
	const Point &attack_position,
	const Point &target,
	std::vector<EnemyBullet*> &output
) const {
	const Point &start = attack_position;

	switch(type) {
		case AttackPatternType::AIMED: {
			BulletSpec aimed_spec{
				start,
				EnemyAttackType::AIMED,
				bullet_spec.get_appearance(),
				bullet_spec.get_speed(),
				bullet_spec.get_damage(),
				bullet_spec.get_radius()};
			output.emplace_back(new EnemyBullet{aimed_spec, target});
			break;
		}
		case AttackPatternType::SPREAD: {
			const double center_angle =
				std::atan2(target.y - start.y, target.x - start.x);
			const double spread_radians = spread_degrees * pi / 180.0;
			for(int i = 0; i < bullet_count; ++i) {
				const double offset = bullet_count == 1
					? 0.0
					: -spread_radians / 2.0 +
						spread_radians * i / (bullet_count - 1);
				BulletSpec spec = directional_spec(start, center_angle + offset);
				output.emplace_back(new EnemyBullet{spec, target});
			}
			break;
		}
		case AttackPatternType::CIRCLE: {
			for(int i = 0; i < bullet_count; ++i) {
				const double angle = 2.0 * pi * i / bullet_count;
				BulletSpec spec = directional_spec(start, angle);
				output.emplace_back(new EnemyBullet{spec, target});
			}
			break;
		}
	}
}

BulletSpec
AttackPattern::directional_spec(
	const Point &attack_position,
	double angle_radians
) const {
	return BulletSpec{
		attack_position,
		EnemyAttackType::DIRECTION,
		bullet_spec.get_appearance(),
		bullet_spec.get_speed(),
		bullet_spec.get_damage(),
		bullet_spec.get_radius(),
		angle_radians};
}
