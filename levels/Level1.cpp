#include "Level1.h"
#include "../data/DataCenter.h"
#include "../bullets/AttackSource.h"
#include "../bullets/AttackPattern.h"
#include "../bullets/BulletSpec.h"
#include "../attacks/FlappyAttack.h"
#include "../attacks/ContinuousFlappyAttackSequence.h"
#include "../shapes/Point.h"
#include "../attacks/RandomCodeAttackSequence.h"

Level1::Level1() : LevelScript(30.0) {}

Level1::~Level1() = default;

void
Level1::on_enter() {
	DataCenter *DC = DataCenter::get_instance();
	(void)DC;

	// Temporarily disabled: Level 1 is currently testing code bullets only.
#if 0
	Point source_position{DC->game_field_width / 2.0, 10.0};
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
	// End of the disabled red-circle bullet source.
#endif

	// Temporarily disabled with the other non-code-bullet attacks.
#if 0
	constexpr double flappy_width = 27.0;
	DC->flappyAttacks.emplace_back(new FlappyAttack{
		Point{
			DC->game_field_width + flappy_width / 2.0,
			DC->game_field_height / 2.0},
		static_cast<double>(DC->game_field_height),
		flappy_width,
		160,
		-42,
		Point{-90.0, 0.0},
		90,
		20,
		30,
		"./assets/image/attacks/flappy-code-left.png",
		"./assets/image/attacks/flappy-code-right.png"});
	// End of the disabled Flappy attack.
#endif

	flappy_attack_sequence =
		std::make_unique<ContinuousFlappyAttackSequence>(1.5, 1.0, 8);
	random_code_attack_sequence =
		std::make_unique<RandomCodeAttackSequence>(5, 30.0, 1, 300.0);
}

void
Level1::on_update() {
	if(flappy_attack_sequence) flappy_attack_sequence->update();
	if(random_code_attack_sequence) random_code_attack_sequence->update();
}

void
Level1::on_draw() {
	if(random_code_attack_sequence)
        random_code_attack_sequence->draw();
}

void
Level1::on_exit() {
	flappy_attack_sequence.reset();
	random_code_attack_sequence.reset();
}
