#ifndef LEVEL2_H_INCLUDED
#define LEVEL2_H_INCLUDED

#include "LevelScript.h"

class Level2 final : public LevelScript
{
public:
	Level2();

private:
	void on_enter() override;
};

#endif
