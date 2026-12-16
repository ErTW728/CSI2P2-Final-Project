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
			waves, definition.duration_seconds, code.amount, 180.0);
	}

	const auto &flappy = setting(CustomAttackType::FLAPPY);
	if(flappy.enabled) {
		for(int i = 0; i < flappy.amount; ++i)
			flappy_sequences.emplace_back(
				std::make_unique<ContinuousFlappyAttackSequence>(
					flappy.interval_seconds,
					1.0 + i * 0.25,
					static_cast<std::size_t>(std::max(4, flappy.amount * 2))));
	}

	const auto &normal = setting(CustomAttackType::FLOWER_BONUS);
	if(normal.enabled) {
		for(int i = 0; i < normal.amount; ++i)
			normal_sequences.emplace_back(
				std::make_unique<NormalBulletAttackSequence>(
					normal.interval_seconds,
					1.0 + i * 0.15,
					NormalBulletPattern::FLOWER_ONLY));
	}

	const auto &bonus = setting(CustomAttackType::BONUS);
	if(bonus.enabled) {
		for(int i = 0; i < bonus.amount; ++i)
			bonus_sequences.emplace_back(
				std::make_unique<NormalBulletAttackSequence>(
					bonus.interval_seconds,
					1.0 + i * 0.15,
					NormalBulletPattern::BONUS_ONLY));
	}

	const auto &surround = setting(CustomAttackType::SURROUND);
	if(surround.enabled) {
		for(int i = 0; i < surround.amount; ++i)
			surround_sequences.emplace_back(
				std::make_unique<NormalBulletAttackSequence>(
					surround.interval_seconds,
					1.0 + i * 0.15,
					NormalBulletPattern::SURROUND_ONLY));
	}

	const auto &cat = setting(CustomAttackType::BOUNCING_CAT);
	if(cat.enabled) {
		for(int i = 0; i < cat.amount; ++i)
			cat_sequences.emplace_back(
				std::make_unique<BouncingCatAttackSequence>(
					cat.interval_seconds, 1.0 + i * 0.15,
					static_cast<std::size_t>(cat.amount)));
	}

	const auto &bus = setting(CustomAttackType::BUS);
	if(bus.enabled) {
		for(int i = 0; i < bus.amount; ++i)
			bus_sequences.emplace_back(std::make_unique<BusAttackSequence>(
				bus.interval_seconds, 1.5 + i * 0.2,
				340.0, 115.0, 165.0, 60));
	}

	const auto &magic = setting(CustomAttackType::ANCIENT_MAGIC);
	if(magic.enabled) {
		for(int i = 0; i < magic.amount; ++i)
			magic_sequences.emplace_back(
				std::make_unique<AncientMagicAttackSequence>(
					magic.interval_seconds, 1.5 + i * 0.15, 130.0, 10));
	}

	const auto &imposter = setting(CustomAttackType::IMPOSTER);
	if(imposter.enabled) {
		for(int i = 0; i < imposter.amount; ++i)
			imposter_sequences.emplace_back(
				std::make_unique<ImposterAttackSequence>(
					imposter.interval_seconds + i * 0.25,
					78.0, 100.0, 120.0, 140.0, 50));
	}

	const auto &sweep = setting(CustomAttackType::SWEEP);
	if(sweep.enabled) {
		for(int i = 0; i < sweep.amount; ++i)
			sweep_sequences.emplace_back(std::make_unique<SweepAttackSequence>(
				sweep.interval_seconds, 1.5 + i * 0.2,
				3.0, 0.16, 155.0, 7, 110.0));
	}
}

void
CustomLevelScript::on_update() {
	if(code_sequence) code_sequence->update();
	for(auto &sequence : flappy_sequences) sequence->update();
	for(auto &sequence : normal_sequences) sequence->update();
	for(auto &sequence : bonus_sequences) sequence->update();
	for(auto &sequence : surround_sequences) sequence->update();
	for(auto &sequence : cat_sequences) sequence->update();
	for(auto &sequence : bus_sequences) sequence->update();
	for(auto &sequence : magic_sequences) sequence->update();
	for(auto &sequence : imposter_sequences) sequence->update();
	for(auto &sequence : sweep_sequences) sequence->update();
}

void
CustomLevelScript::on_draw() {
	if(code_sequence) code_sequence->draw();
	for(const auto &sequence : sweep_sequences) sequence->draw();
}

void
CustomLevelScript::on_exit() {
	code_sequence.reset();
	flappy_sequences.clear();
	normal_sequences.clear();
	bonus_sequences.clear();
	surround_sequences.clear();
	cat_sequences.clear();
	bus_sequences.clear();
	magic_sequences.clear();
	imposter_sequences.clear();
	sweep_sequences.clear();
}
