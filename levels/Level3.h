#ifndef LEVEL3_H_INCLUDED
#define LEVEL3_H_INCLUDED

#include "LevelScript.h"
#include <memory>

class RandomCodeAttackSequence;
class RandomFlappyAttackSequence;
class NormalBulletAttackSequence;
class BusAttackSequence;
class AncientMagicAttackSequence;
class ImposterAttackSequence;

class Level3 final : public LevelScript
{
public:
	Level3();
	~Level3() override;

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
	bool cat_spawned;
};

#endif
