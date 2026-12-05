#include "DataCenter.h"
#include <cstring>
#include "../Level.h"
#include "../Player.h"
#include "../main_character.h"
#include "../bullets/EnemyBullet.h"
#include "../bullets/AttackSource.h"
#include "../attacks/FlappyAttack.h"
#include "../bullets/TextBullet.h"
#include "../attacks/BouncingCatAttack.h"
#include "../attacks/BusAttack.h"
#include "../attacks/AncientMagicAttack.h"
#include "../attacks/ImposterAttack.h"

// fixed settings
namespace DataSetting {
	constexpr double FPS = 60;
	constexpr int window_width = 800;
	constexpr int window_height = 600;
	constexpr int game_field_width = 800;
	constexpr int game_field_height = 600;
}

DataCenter::DataCenter() {
	this->FPS = DataSetting::FPS;
	this->window_width = DataSetting::window_width;
	this->window_height = DataSetting::window_height;
	this->game_field_width = DataSetting::game_field_width;
	this->game_field_height = DataSetting::game_field_height;
	memset(key_state, false, sizeof(key_state));
	memset(prev_key_state, false, sizeof(prev_key_state));
	mouse = Point(0, 0);
	memset(mouse_state, false, sizeof(mouse_state));
	memset(mouse_pressed, false, sizeof(mouse_pressed));
	memset(prev_mouse_state, false, sizeof(prev_mouse_state));
	player = new Player();
	level = new Level();
	hero=new Hero();
}

DataCenter::~DataCenter() {
	delete player;
	delete level;
	delete hero;
	for(EnemyBullet *&b : enemyBullets) {
		delete b;
	}
	for(AttackSource *&source : attackSources) {
		delete source;
	}
	for(FlappyAttack *&attack : flappyAttacks) {
		delete attack;
	}
	for(TextBullet *&bullet : textBullets) {
		delete bullet;
	}
	for(BouncingCatAttack *&cat : catAttacks) {
		delete cat;
	}
	for(BusAttack *&bus : busAttacks) {
		delete bus;
	}
	for(AncientMagicAttack *&magic : ancientMagicAttacks) {
		delete magic;
	}
	for(ImposterAttack *&imposter : imposterAttacks) {
		delete imposter;
	}
}
