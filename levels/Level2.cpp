#include "Level2.h"
#include "../data/DataCenter.h"
#include "../bullets/AttackSource.h"
#include "../bullets/AttackPattern.h"
#include "../bullets/BulletSpec.h"
#include "../attacks/RandomCodeAttackSequence.h"
#include "../attacks/RandomFlappyAttackSequence.h"
#include "../attacks/NormalBulletAttackSequence.h"
#include "../attacks/BouncingCatAttack.h"
#include "../attacks/BusAttackSequence.h"
#include "../attacks/AncientMagicAttackSequence.h"
#include "../attacks/ImposterAttackSequence.h"
#include "../shapes/Point.h"

Level2::Level2() : LevelScript(40.0), cat_spawned(false) {}

Level2::~Level2() = default;

void
Level2::on_enter() {
	// Temporarily disabled: all levels currently use code bullets only.
#if 0
	DataCenter *DC = DataCenter::get_instance();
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
		source_position, 20, 20, attack_pattern, 10});
#endif
	cat_spawned = false;
	code_attack_sequence =
		std::make_unique<RandomCodeAttackSequence>(4, 40.0, 2, 180.0);
	flappy_attack_sequence =
		std::make_unique<RandomFlappyAttackSequence>(2, 40.0);
	normal_bullet_sequence =
		std::make_unique<NormalBulletAttackSequence>(7.0, 3.0);
	bus_attack_sequence = std::make_unique<BusAttackSequence>(
		14.0, 6.0, 300.0, 100.0, 165.0, 50);
	ancient_magic_sequence = std::make_unique<AncientMagicAttackSequence>(
		16.0, 9.0, 110.0, 8);
	imposter_sequence = std::make_unique<ImposterAttackSequence>(
		7.0, 70.0, 90.0, 90.0, 100.0, 40);
}

void
Level2::on_update() {
	if(!cat_spawned) {
		DataCenter::get_instance()->catAttacks.emplace_back(
			new BouncingCatAttack{
				BouncingCatAttack::default_image_path,
				64.0, 165.0, 180.0, 35, 60});
		cat_spawned = true;
	}
	if(code_attack_sequence) code_attack_sequence->update();
	if(flappy_attack_sequence) flappy_attack_sequence->update();
	if(normal_bullet_sequence) normal_bullet_sequence->update();
	if(bus_attack_sequence) bus_attack_sequence->update();
	if(ancient_magic_sequence) ancient_magic_sequence->update();
	if(imposter_sequence) imposter_sequence->update();
}

void
Level2::on_draw() {
	if(code_attack_sequence) code_attack_sequence->draw();
}

void
Level2::on_exit() {
	code_attack_sequence.reset();
	flappy_attack_sequence.reset();
	normal_bullet_sequence.reset();
	bus_attack_sequence.reset();
	ancient_magic_sequence.reset();
	imposter_sequence.reset();
	cat_spawned = false;
}
