#ifndef FLAPPY_ATTACK_TEMPLATES_H_INCLUDED
#define FLAPPY_ATTACK_TEMPLATES_H_INCLUDED

#include <memory>
#include <vector>

class FlappyAttack;

enum class FlappyAttackTemplate
{
	VERTICAL_CENTER,
	GAP_HIGH,
	GAP_LOW,
	SLANT_FORWARD,
	SLANT_BACKWARD,
	FAST_NARROW,
	SLOW_WIDE,
	REVERSE_FROM_LEFT,
	TOP_DOWN,
	BOTTOM_UP,
	DIAGONAL_DOWN_LEFT,
	DIAGONAL_UP_RIGHT,
	TEMPLATE_COUNT
};

namespace FlappyAttackTemplates
{
	std::unique_ptr<FlappyAttack> create(
		FlappyAttackTemplate type,
		double transverse_ratio);
	std::vector<FlappyAttackTemplate> all();
}

#endif
