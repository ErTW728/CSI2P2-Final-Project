#ifndef LEVEL1_H_INCLUDED
#define LEVEL1_H_INCLUDED

#include "LevelScript.h"
#include <memory>

class ContinuousFlappyAttackSequence;
class RandomCodeAttackSequence;

class Level1 final : public LevelScript
{
public:
	Level1();
	~Level1() override;

private:
	void on_enter() override;
	void on_update() override;
	void on_draw() override;
	void on_exit() override;

	std::unique_ptr<ContinuousFlappyAttackSequence> flappy_attack_sequence;
	std::unique_ptr<RandomCodeAttackSequence> random_code_attack_sequence;
};

#endif
