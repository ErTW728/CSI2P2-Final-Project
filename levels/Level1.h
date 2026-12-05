#ifndef LEVEL1_H_INCLUDED
#define LEVEL1_H_INCLUDED

#include "LevelScript.h"

class Level1 final : public LevelScript
{
public:
	Level1();

private:
	void on_enter() override;
};

#endif
