#ifndef RANDOM_CODE_ATTACK_SEQUENCE_H_INCLUDED
#define RANDOM_CODE_ATTACK_SEQUENCE_H_INCLUDED

#include "CodeAttackTemplates.h"
#include <memory>
#include <random>
#include <vector>

class CodeLineAttack;

/**
 * @brief Picks unique code attack templates and schedules multi-attack waves.
 */
class RandomCodeAttackSequence
{
public:
	RandomCodeAttackSequence(
		int wave_count,
		double level_duration_seconds,
		int attacks_per_wave = 1,
		double minimum_hero_distance = 180.0);
	~RandomCodeAttackSequence();

	void update();
	void draw() const;
	const std::vector<CodeAttackTemplate> &get_selected_templates() const {
		return selected_templates;
	}

private:
	void spawn_next_wave();
	std::unique_ptr<CodeLineAttack> create_positioned_attack(
		CodeAttackTemplate type);

	std::vector<CodeAttackTemplate> selected_templates;
	std::vector<int> spawn_frames;
	std::vector<std::unique_ptr<CodeLineAttack>> active_attacks;
	std::mt19937 random_engine;
	int elapsed_frames;
	int attacks_per_wave;
	double minimum_hero_distance;
	size_t next_wave;
	size_t next_template;
};

#endif
