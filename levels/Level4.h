#ifndef LEVEL4_H_INCLUDED
#define LEVEL4_H_INCLUDED

#include "LevelScript.h"
#include <memory>

class RandomCodeAttackSequence;
class RandomFlappyAttackSequence;
class NormalBulletAttackSequence;
class BusAttackSequence;
class AncientMagicAttackSequence;
class ImposterAttackSequence;
class SweepAttackSequence;

class Level4 final : public LevelScript
{
public:
	Level4();
	~Level4() override;

private:
	void on_enter() override;
	void on_update() override;
	void on_draw() override;
	void on_exit() override;

	std::unique_ptr<RandomCodeAttackSequence> code_attack_sequence;
	std::unique_ptr<RandomFlappyAttackSequence> flappy_attack_sequence;
	std::unique_ptr<NormalBulletAttackSequence> normal_bullet_sequence;
	std::unique_ptr<BusAttackSequence> bus_attack_sequence;
	std::unique_ptr<AncientMagicAttackSequence> ancient_magic_sequence;
	std::unique_ptr<ImposterAttackSequence> imposter_sequence;
	std::unique_ptr<SweepAttackSequence> sweep_attack_sequence;
	bool cat_spawned;
};

#endif
