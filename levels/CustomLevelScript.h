#ifndef CUSTOM_LEVEL_SCRIPT_H_INCLUDED
#define CUSTOM_LEVEL_SCRIPT_H_INCLUDED

#include "LevelScript.h"
#include "LevelDesignConfig.h"
#include <memory>
#include <vector>

class RandomCodeAttackSequence;
class ContinuousFlappyAttackSequence;
class NormalBulletAttackSequence;
class BouncingCatAttackSequence;
class BusAttackSequence;
class AncientMagicAttackSequence;
class ImposterAttackSequence;
class SweepAttackSequence;

class CustomLevelScript final : public LevelScript
{
public:
	explicit CustomLevelScript(const CustomLevelDefinition &definition);
	~CustomLevelScript() override;

protected:
	void on_enter() override;
	void on_update() override;
	void on_draw() override;
	void on_exit() override;

private:
	const CustomAttackSetting &setting(CustomAttackType type) const;
	CustomLevelDefinition definition;
	std::unique_ptr<RandomCodeAttackSequence> code_sequence;
	std::vector<std::unique_ptr<ContinuousFlappyAttackSequence>> flappy_sequences;
	std::vector<std::unique_ptr<NormalBulletAttackSequence>> normal_sequences;
	std::vector<std::unique_ptr<NormalBulletAttackSequence>> bonus_sequences;
	std::vector<std::unique_ptr<NormalBulletAttackSequence>> surround_sequences;
	std::vector<std::unique_ptr<BouncingCatAttackSequence>> cat_sequences;
	std::vector<std::unique_ptr<BusAttackSequence>> bus_sequences;
	std::vector<std::unique_ptr<AncientMagicAttackSequence>> magic_sequences;
	std::vector<std::unique_ptr<ImposterAttackSequence>> imposter_sequences;
	std::vector<std::unique_ptr<SweepAttackSequence>> sweep_sequences;
};

#endif
