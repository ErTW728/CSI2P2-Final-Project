#ifndef LEVEL4_H_INCLUDED
#define LEVEL4_H_INCLUDED

#include "LevelScript.h"

class Level4 final : public LevelScript
{
public:
	Level4();

private:
	void on_enter() override;
};

#endif
