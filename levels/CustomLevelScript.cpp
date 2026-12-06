#include "CustomLevelScript.h"
#include "../attacks/RandomCodeAttackSequence.h"
#include "../attacks/ContinuousFlappyAttackSequence.h"
#include "../attacks/NormalBulletAttackSequence.h"
#include "../attacks/BouncingCatAttackSequence.h"
#include "../attacks/BusAttackSequence.h"
#include "../attacks/AncientMagicAttackSequence.h"
#include "../attacks/ImposterAttackSequence.h"
#include "../attacks/SweepAttackSequence.h"
#include <algorithm>
#include <cmath>

CustomLevelScript::CustomLevelScript(
	const CustomLevelDefinition &definition
) :
	LevelScript(definition.duration_seconds),
	definition(definition)
{}

CustomLevelScript::~CustomLevelScript() = default;

const CustomAttackSetting &
CustomLevelScript::setting(CustomAttackType type) const {
	return definition.attacks[static_cast<std::size_t>(type)];
}

void
CustomLevelScript::on_enter() {
	const auto &code = setting(CustomAttackType::CODE);
	if(code.enabled) {
		const int waves = std::max(1, static_cast<int>(std::round(
			definition.duration_seconds / code.interval_seconds)));
		code_sequence = std::make_unique<RandomCodeAttackSequence>(
			waves, definition.duration_seconds, 1, 180.0);
	}

	const auto &flappy = setting(CustomAttackType::FLAPPY);
	if(flappy.enabled)
		flappy_sequence = std::make_unique<ContinuousFlappyAttackSequence>(
			flappy.interval_seconds, 1.0, 8);

	const auto &normal = setting(CustomAttackType::FLOWER_BONUS);
	if(normal.enabled)
		normal_sequence = std::make_unique<NormalBulletAttackSequence>(
			normal.interval_seconds, 1.0);

	const auto &cat = setting(CustomAttackType::BOUNCING_CAT);
	if(cat.enabled)
		cat_sequence = std::make_unique<BouncingCatAttackSequence>(
			cat.interval_seconds, 1.0, 4);

	const auto &bus = setting(CustomAttackType::BUS);
	if(bus.enabled)
		bus_sequence = std::make_unique<BusAttackSequence>(
			bus.interval_seconds, 1.5, 340.0, 115.0, 165.0, 60);

	const auto &magic = setting(CustomAttackType::ANCIENT_MAGIC);
	if(magic.enabled)
		magic_sequence = std::make_unique<AncientMagicAttackSequence>(
			magic.interval_seconds, 1.5, 130.0, 10);

	const auto &imposter = setting(CustomAttackType::IMPOSTER);
	if(imposter.enabled)
		imposter_sequence = std::make_unique<ImposterAttackSequence>(
			imposter.interval_seconds, 78.0, 100.0, 120.0, 140.0, 50);

	const auto &sweep = setting(CustomAttackType::SWEEP);
	if(sweep.enabled)
		sweep_sequence = std::make_unique<SweepAttackSequence>(
			sweep.interval_seconds, 1.5, 3.0, 0.16, 155.0, 7, 110.0);
}

void
CustomLevelScript::on_update() {
	if(code_sequence) code_sequence->update();
	if(flappy_sequence) flappy_sequence->update();
	if(normal_sequence) normal_sequence->update();
	if(cat_sequence) cat_sequence->update();
	if(bus_sequence) bus_sequence->update();
	if(magic_sequence) magic_sequence->update();
	if(imposter_sequence) imposter_sequence->update();
	if(sweep_sequence) sweep_sequence->update();
}

void
CustomLevelScript::on_draw() {
	if(code_sequence) code_sequence->draw();
	if(sweep_sequence) sweep_sequence->draw();
}

void
CustomLevelScript::on_exit() {
	code_sequence.reset();
	flappy_sequence.reset();
	normal_sequence.reset();
	cat_sequence.reset();
	bus_sequence.reset();
	magic_sequence.reset();
	imposter_sequence.reset();
	sweep_sequence.reset();
}
