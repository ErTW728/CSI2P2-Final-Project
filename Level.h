#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED

#include <memory>
#include "./levels/LevelScript.h"

struct CustomLevelDefinition;

/**
 * @brief The class manages data of each level.
 * @details Owns the active level script and switches between levels.
 * @see DataCenter::level
 */
class Level
{
public:
	Level() {}
	void init();
	void load_level(int lvl);
	bool switch_level(int lvl);
	bool next_level();
	bool has_next_level() const;
	bool start_designer_level(const CustomLevelDefinition &definition);
	bool is_designer_level() const { return designer_test_mode; }
	void enter_preparation();
	void restore_preparation(int completed_level);
	bool is_complete() const;
	void skip_current_section();
	int total_level_count() const;
	int elapsed_seconds() const;
	int safety_seconds_remaining() const;
	int current_level() const { return level; }
	void update();
	void draw();
private:
	/** @brief The index of current level. */
	int level;
	bool designer_test_mode;
	/** @brief Event and attack script owned by the current level. */
	std::unique_ptr<LevelScript> script;
};

#endif
