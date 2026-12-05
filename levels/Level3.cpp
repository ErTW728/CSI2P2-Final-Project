#include "Level3.h"
#include "../data/DataCenter.h"
#include "../bullets/AttackSource.h"
#include "../bullets/AttackPattern.h"
#include "../bullets/BulletSpec.h"
#include "../shapes/Point.h"

Level3::Level3() : LevelScript(50.0) {}

void
Level3::on_enter() {
	DataCenter *DC = DataCenter::get_instance();
	Point source_position{DC->game_field_length / 2.0, 10.0};
	BulletSpec bullet_spec{
		source_position,
		EnemyAttackType::AIMED,
		EnemyBulletAppearance::RED_CIRCLE,
		180,
		10,
		8};
	AttackPattern *attack_pattern = new AttackPattern{
		AttackPatternType::AIMED,
		bullet_spec,
		static_cast<int>(DC->FPS)};
	DC->attackSources.emplace_back(new AttackSource{
		source_position, 20, 20, attack_pattern, 10});
}
