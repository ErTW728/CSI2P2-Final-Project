#include "Level.h"
#include "Utils.h"
#include "bullets/EnemyBullet.h"
#include "bullets/TextBullet.h"
#include "bullets/AttackSource.h"
#include "attacks/FlappyAttack.h"
#include "attacks/BouncingCatAttack.h"
#include "attacks/BusAttack.h"
#include "attacks/AncientMagicAttack.h"
#include "attacks/ImposterAttack.h"
#include "data/DataCenter.h"
#include "Player.h"
#include "levels/LevelDesignConfig.h"
#include "levels/CustomLevelScript.h"
#include <limits>

int
Level::total_level_count() const {
	return std::numeric_limits<int>::max();
}

void
Level::init() {
	level = -1;
	designer_test_mode = false;
	script.reset();
}

/**
 * @brief Loads the event script for a level.
 * @param lvl level index. The path format is a fixed setting in code.
 * @details Monster spawning and road-path loading are intentionally disabled.
 */
void
Level::load_level(int lvl) {
	GAME_ASSERT(lvl >= 1, "level index out of range.");

	level = lvl;
	script = LevelScript::create(lvl);
	GAME_ASSERT(script != nullptr, "cannot create level script.");
	script->enter();
	debug_log("<Level> load level %d.\n", lvl);
}

bool
Level::switch_level(int lvl) {
	if(lvl < 1) {
		debug_log("<Level> cannot switch to invalid level %d.\n", lvl);
		return false;
	}

	DataCenter *DC = DataCenter::get_instance();
	if(script) {
		script->exit();
		script.reset();
	}
	for(EnemyBullet *bullet : DC->enemyBullets) delete bullet;
	DC->enemyBullets.clear();
	for(TextBullet *bullet : DC->textBullets) delete bullet;
	DC->textBullets.clear();
	for(AttackSource *source : DC->attackSources) delete source;
	DC->attackSources.clear();
	for(FlappyAttack *attack : DC->flappyAttacks) delete attack;
	DC->flappyAttacks.clear();
	for(BouncingCatAttack *cat : DC->catAttacks) delete cat;
	DC->catAttacks.clear();
	for(BusAttack *bus : DC->busAttacks) delete bus;
	DC->busAttacks.clear();
	for(AncientMagicAttack *magic : DC->ancientMagicAttacks) delete magic;
	DC->ancientMagicAttacks.clear();
	for(ImposterAttack *imposter : DC->imposterAttacks) delete imposter;
	DC->imposterAttacks.clear();

	designer_test_mode = false;
	load_level(lvl);
	debug_log("<Level> switched to level %d.\n", lvl);
	return true;
}

bool
Level::next_level() {
	if(designer_test_mode) return false;
	return switch_level(level < 1 ? 1 : level + 1);
}

bool
Level::has_next_level() const {
	return level >= 1 && !designer_test_mode;
}

bool
Level::start_designer_level(const CustomLevelDefinition &definition) {
	enter_preparation();
	level = 1;
	designer_test_mode = true;
	script = std::make_unique<CustomLevelScript>(definition);
	script->enter();
	debug_log(
		"<Level> started single designer level (%.1f seconds, %d past exams).\n",
		definition.duration_seconds,
		definition.initial_past_exams);
	return true;
}

void
Level::enter_preparation() {
	DataCenter *DC = DataCenter::get_instance();
	if(script) {
		script->exit();
		script.reset();
	}
	for(EnemyBullet *bullet : DC->enemyBullets) delete bullet;
	DC->enemyBullets.clear();
	for(TextBullet *bullet : DC->textBullets) delete bullet;
	DC->textBullets.clear();
	for(AttackSource *source : DC->attackSources) delete source;
	DC->attackSources.clear();
	for(FlappyAttack *attack : DC->flappyAttacks) delete attack;
	DC->flappyAttacks.clear();
	for(BouncingCatAttack *cat : DC->catAttacks) delete cat;
	DC->catAttacks.clear();
	for(BusAttack *bus : DC->busAttacks) delete bus;
	DC->busAttacks.clear();
	for(AncientMagicAttack *magic : DC->ancientMagicAttacks) delete magic;
	DC->ancientMagicAttacks.clear();
	for(ImposterAttack *imposter : DC->imposterAttacks) delete imposter;
	DC->imposterAttacks.clear();

	// Future preparation events and player-state recovery belong here.
	debug_log("<Level> entered preparation after level %d.\n", level);
}

void
Level::restore_preparation(int completed_level) {
	enter_preparation();
	level = completed_level < -1 ? -1 : completed_level;
	designer_test_mode = false;
	debug_log(
		"<Level> restored preparation progress after level %d.\n",
		level);
}

bool
Level::is_complete() const {
	return script && script->is_complete();
}

void
Level::skip_current_section() {
	if(script) script->skip_to_end();
}

int
Level::elapsed_seconds() const {
	return script ? script->elapsed_seconds() : 0;
}

int
Level::safety_seconds_remaining() const {
	return script ? script->safety_seconds_remaining() : 0;
}

/**
 * @brief Updates only the current level event script.
*/
void
Level::update() {
	if(script) script->update();
}

void
Level::draw() {
	if(level == -1) return;
	if(script) script->draw();
}
