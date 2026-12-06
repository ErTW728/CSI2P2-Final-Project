#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED

#include <memory>
#include "./levels/LevelScript.h"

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
	void enter_preparation();
	bool is_complete() const;
	int total_level_count() const;
	int elapsed_seconds() const;
	int safety_seconds_remaining() const;
	int current_level() const { return level; }
	void update();
	void draw();
private:
	/** @brief The index of current level. */
	int level;
	/** @brief Event and attack script owned by the current level. */
	std::unique_ptr<LevelScript> script;
};

#endif
