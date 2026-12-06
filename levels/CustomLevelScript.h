#ifndef CUSTOM_LEVEL_SCRIPT_H_INCLUDED
#define CUSTOM_LEVEL_SCRIPT_H_INCLUDED

#include "LevelScript.h"
#include "LevelDesignConfig.h"
#include <memory>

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
	std::unique_ptr<ContinuousFlappyAttackSequence> flappy_sequence;
	std::unique_ptr<NormalBulletAttackSequence> normal_sequence;
	std::unique_ptr<BouncingCatAttackSequence> cat_sequence;
	std::unique_ptr<BusAttackSequence> bus_sequence;
	std::unique_ptr<AncientMagicAttackSequence> magic_sequence;
	std::unique_ptr<ImposterAttackSequence> imposter_sequence;
	std::unique_ptr<SweepAttackSequence> sweep_sequence;
};

#endif
