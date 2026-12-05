#ifndef LEVEL3_H_INCLUDED
#define LEVEL3_H_INCLUDED

#include "LevelScript.h"

class Level3 final : public LevelScript
{
public:
	Level3();

private:
	void on_enter() override;
};

#endif
