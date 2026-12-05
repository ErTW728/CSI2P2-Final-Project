#include "Level1.h"
#include "../data/DataCenter.h"
#include "../bullets/AttackSource.h"
#include "../bullets/AttackPattern.h"
#include "../bullets/BulletSpec.h"
#include "../attacks/FlappyAttack.h"
#include "../shapes/Point.h"

Level1::Level1() : LevelScript(30.0) {}

void
Level1::on_enter() {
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
		source_position,
		20, 20,
		attack_pattern,
		10});

	constexpr double flappy_width = 27.0;
	DC->flappyAttacks.emplace_back(new FlappyAttack{
		Point{
			DC->game_field_length + flappy_width / 2.0,
			DC->game_field_length / 2.0},
		static_cast<double>(DC->game_field_length),
		flappy_width,
		160,
		-42,
		Point{-90.0, 0.0},
		90,
		20,
		30,
		"./assets/image/attacks/flappy-code-left.png",
		"./assets/image/attacks/flappy-code-right.png"});
}
