#include "Level.h"
#include <string>
#include "Utils.h"
#include "monsters/Monster.h"
#include "towers/Tower.h"
#include "towers/Bullet.h"
#include "bullets/EnemyBullet.h"
#include "bullets/AttackSource.h"
#include "bullets/AttackPattern.h"
#include "bullets/BulletSpec.h"
#include "attacks/FlappyAttack.h"
#include "data/DataCenter.h"
#include <allegro5/allegro_primitives.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include <array>

using namespace std;

// fixed settings
namespace LevelSetting {
	constexpr char level_path_format[] = "./assets/level/LEVEL%d.txt";
	//! @brief Grid size for each level.
	constexpr array<int, 4> grid_size = {
		40, 40, 40, 40
	};
	constexpr int monster_spawn_rate = 90;
};

void
Level::init() {
	level = -1;
	grid_w = -1;
	grid_h = -1;
	monster_spawn_counter = 0;
}

/**
 * @brief Loads level data from input file. The input file is required to follow the format.
 * @param lvl level index. The path format is a fixed setting in code.
 * @details The content of the input file should be formatted as follows:
 *          * Total number of monsters.
 *          * Number of each different number of monsters. The order and number follows the definition of MonsterType.
 *          * Indefinite number of Point (x, y), represented in grid format.
 * @see level_path_format
 * @see MonsterType
 */
void
Level::load_level(int lvl) {
	DataCenter *DC = DataCenter::get_instance();
	GAME_ASSERT(
		lvl >= 1 && lvl <= static_cast<int>(LevelSetting::grid_size.size()),
		"level index out of range.");

	char buffer[50];
	sprintf(buffer, LevelSetting::level_path_format, lvl);
	FILE *f = fopen(buffer, "r");
	GAME_ASSERT(f != nullptr, "cannot find level.");
	level = lvl;
	const int grid_index = lvl - 1;
	grid_w = DC->game_field_length / LevelSetting::grid_size[grid_index];
	grid_h = DC->game_field_length / LevelSetting::grid_size[grid_index];
	monster_spawn_counter = 0;
	num_of_monsters.clear();
	road_path.clear();

	int num;
	// read total number of monsters & number of each monsters
	fscanf(f, "%d", &num);
	for(size_t i = 0; i < static_cast<size_t>(MonsterType::MONSTERTYPE_MAX); ++i) {
		fscanf(f, "%d", &num);
		num_of_monsters.emplace_back(num);
	}

	// read road path
	while(fscanf(f, "%d", &num) != EOF) {
		int w = num % grid_w;
		int h = num / grid_h;
		road_path.emplace_back(w, h);
	}

	// Default invisible source. Future levels can replace this with visible
	// JPG/GIF sources or additional attack patterns.
	Point source_position{DC->game_field_length / 2.0, 10.0};
	BulletSpec bullet_spec{
		source_position,
		EnemyAttackType::AIMED,
		EnemyBulletAppearance::RED_CIRCLE,
		180,
		10,
		8};
	AttackPattern *attack_pattern = new AttackPattern{
		AttackPatternType::AIMED,
		bullet_spec,
		static_cast<int>(DC->FPS)};
	DC->attackSources.emplace_back(new AttackSource{
		source_position,
		20, 20,
		attack_pattern,
		10});
	if(lvl == 1) {
		DC->flappyAttacks.emplace_back(new FlappyAttack{
			Point{DC->game_field_length + 20.0, DC->game_field_length / 2.0},
			static_cast<double>(DC->game_field_length),
			40,
			160,
			0,
			Point{-90.0, 0.0},
			90,
			20});
	}
	debug_log("<Level> load level %d.\n", lvl);
}

bool
Level::switch_level(int lvl) {
	if(lvl < 1 || lvl > static_cast<int>(LevelSetting::grid_size.size())) {
		debug_log("<Level> cannot switch to invalid level %d.\n", lvl);
		return false;
	}

	DataCenter *DC = DataCenter::get_instance();
	for(Monster *monster : DC->monsters) delete monster;
	DC->monsters.clear();
	for(Tower *tower : DC->towers) delete tower;
	DC->towers.clear();
	for(Bullet *bullet : DC->towerBullets) delete bullet;
	DC->towerBullets.clear();
	for(EnemyBullet *bullet : DC->enemyBullets) delete bullet;
	DC->enemyBullets.clear();
	for(AttackSource *source : DC->attackSources) delete source;
	DC->attackSources.clear();
	for(FlappyAttack *attack : DC->flappyAttacks) delete attack;
	DC->flappyAttacks.clear();

	load_level(lvl);
	debug_log("<Level> switched to level %d.\n", lvl);
	return true;
}

bool
Level::next_level() {
	return switch_level(level < 1 ? 1 : level + 1);
}

bool
Level::has_next_level() const {
	return level >= 1 && level < static_cast<int>(LevelSetting::grid_size.size());
}

void
Level::enter_preparation() {
	DataCenter *DC = DataCenter::get_instance();
	for(Monster *monster : DC->monsters) delete monster;
	DC->monsters.clear();
	for(Tower *tower : DC->towers) delete tower;
	DC->towers.clear();
	for(Bullet *bullet : DC->towerBullets) delete bullet;
	DC->towerBullets.clear();
	for(EnemyBullet *bullet : DC->enemyBullets) delete bullet;
	DC->enemyBullets.clear();
	for(AttackSource *source : DC->attackSources) delete source;
	DC->attackSources.clear();
	for(FlappyAttack *attack : DC->flappyAttacks) delete attack;
	DC->flappyAttacks.clear();

	// Future preparation events and player-state recovery belong here.
	debug_log("<Level> entered preparation after level %d.\n", level);
}

/**
 * @brief Updates monster_spawn_counter and create monster if needed.
*/
void
Level::update() {
	if(monster_spawn_counter) {
		monster_spawn_counter--;
		return;
	}
	DataCenter *DC = DataCenter::get_instance();

	for(size_t i = 0; i < num_of_monsters.size(); ++i) {
		if(num_of_monsters[i] == 0) continue;
		DC->monsters.emplace_back(Monster::create_monster(static_cast<MonsterType>(i), DC->level->get_road_path()));
		num_of_monsters[i]--;
		break;
	}
	monster_spawn_counter = LevelSetting::monster_spawn_rate;
}

void
Level::draw() {
	if(level == -1) return;
	const int grid_index = level - 1;
	for(auto &[i, j] : road_path) {
		int x1 = i * LevelSetting::grid_size[grid_index];
		int y1 = j * LevelSetting::grid_size[grid_index];
		int x2 = x1 + LevelSetting::grid_size[grid_index];
		int y2 = y1 + LevelSetting::grid_size[grid_index];
		al_draw_filled_rectangle(x1, y1, x2, y2, al_map_rgb(255, 244, 173));
	}
}

bool
Level::is_onroad(const Rectangle &region) {
	for(const Point &grid : road_path) {
		if(grid_to_region(grid).overlap(region))
			return true;
	}
	return false;
}

Rectangle
Level::grid_to_region(const Point &grid) const {
	const int grid_index = level - 1;
	int x1 = grid.x * LevelSetting::grid_size[grid_index];
	int y1 = grid.y * LevelSetting::grid_size[grid_index];
	int x2 = x1 + LevelSetting::grid_size[grid_index];
	int y2 = y1 + LevelSetting::grid_size[grid_index];
	return Rectangle{x1, y1, x2, y2};
}
