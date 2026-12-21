#ifndef CODE_ATTACK_TEMPLATES_H_INCLUDED
#define CODE_ATTACK_TEMPLATES_H_INCLUDED

#include <memory>
#include <vector>

class CodeLineAttack;

enum class CodeAttackTemplate
{
	OUTPUT_STREAM,
	DODGE_LOOP,
	FOR_LOOP,
	FINAL_RETURN,
	HELLO_WORLD,
	SCANF_INPUT,
	STRUCT_PLAYER,
	IF_DODGE,
	VECTOR_PUSH,
	SPAWN_FUNCTION,
	HERO_POINTER,
	SWITCH_STATE,
	ARRAY_PATTERN,
	ENEMY_CLASS,
	FIRE_LAMBDA,
	INCLUDE_IOSTREAM,
	USING_NAMESPACE,
	DO_WHILE_MOVE,
	TRY_CATCH,
	PHASE_ENUM,
	FUNCTION_TEMPLATE,
	DYNAMIC_ARRAY,
	CONTINUE_DANGER,
	MAIN_FUNCTION,
	TEMPLATE_COUNT
};

/**
 * @brief Reusable presets for code-line attacks.
 */
namespace CodeAttackTemplates
{
	std::unique_ptr<CodeLineAttack> create(CodeAttackTemplate type);
	std::unique_ptr<CodeLineAttack> create(
		CodeAttackTemplate type,
		double spawn_x,
		double spawn_y);
	std::vector<CodeAttackTemplate> all();
}

#endif
