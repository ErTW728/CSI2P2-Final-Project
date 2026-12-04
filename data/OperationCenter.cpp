#include "OperationCenter.h"
#include "DataCenter.h"
#include "../monsters/Monster.h"
#include "../towers/Tower.h"
#include "../towers/Bullet.h"
#include "../Player.h"
#include "../main_character.h"
#include "../bullets/AttackSource.h"
#include "../bullets/EnemyBullet.h"
#include "../attacks/FlappyAttack.h"

OperationCenter::OperationCenter() {
}

OperationCenter::~OperationCenter() {
}

void OperationCenter::update() {
	// Update monsters.
	_update_monster();
	// Update towers.
	_update_tower();
	// Update tower bullets.
	_update_towerBullet();
	// Update attack sources, then update their bullets.
	_update_attackSource();
	_update_flappyAttack();
	_update_enemyBullet();
	// If any bullet overlaps with any monster, we delete the bullet, reduce the HP of the monster, and delete the monster if necessary.
	_update_monster_towerBullet();
	// If any monster reaches the end, hurt the player and delete the monster.
	_update_monster_player();
}

void OperationCenter::_update_flappyAttack() {
	DataCenter *DC = DataCenter::get_instance();
	for(size_t i = 0; i < DC->flappyAttacks.size();) {
		FlappyAttack *attack = DC->flappyAttacks[i];
		attack->update(DC->FPS);
		if(DC->hero && DC->hero->shape && attack->can_damage() &&
			attack->hits(*DC->hero->shape)) {
			DC->player->take_damage(attack->get_damage());
			attack->register_damage();
		}
		if(attack->is_outside(DC->game_field_length)) {
			delete attack;
			DC->flappyAttacks.erase(DC->flappyAttacks.begin() + i);
			continue;
		}
		++i;
	}
}

void OperationCenter::_update_attackSource() {
	DataCenter *DC = DataCenter::get_instance();
	if(!DC->hero || !DC->hero->shape) return;

	Point target{DC->hero->shape->center_x(), DC->hero->shape->center_y()};
	for(AttackSource *source : DC->attackSources) {
		source->update(target, DC->enemyBullets);
		if(source->can_damage_hero() &&
			DC->hero->shape->overlap(*source->shape)) {
			DC->player->take_damage(source->get_contact_damage());
			source->register_hero_contact();
		}
	}
}

void OperationCenter::_update_enemyBullet() {
	DataCenter *DC = DataCenter::get_instance();
	for(size_t i = 0; i < DC->enemyBullets.size();) {
		EnemyBullet *bullet = DC->enemyBullets[i];
		bullet->update();

		if(DC->hero && DC->hero->shape &&
			DC->hero->shape->overlap(*bullet->shape)) {
			DC->player->emotional_damage(bullet->get_damage());
			delete bullet;
			DC->enemyBullets.erase(DC->enemyBullets.begin() + i);
			continue;
		}

		if(bullet->is_outside()) {
			delete bullet;
			DC->enemyBullets.erase(DC->enemyBullets.begin() + i);
			continue;
		}

		++i;
	}
}

void OperationCenter::_update_monster() {
	std::vector<Monster*> &monsters = DataCenter::get_instance()->monsters;
	for(Monster *monster : monsters)
		monster->update();
}

void OperationCenter::_update_tower() {
	std::vector<Tower*> &towers = DataCenter::get_instance()->towers;
	for(Tower *tower : towers)
		tower->update();
}

void OperationCenter::_update_towerBullet() {
	std::vector<Bullet*> &towerBullets = DataCenter::get_instance()->towerBullets;
	for(Bullet *towerBullet : towerBullets)
		towerBullet->update();
	// Detect if a bullet flies too far (exceeds its fly distance limit), which means the bullet lifecycle has ended.
	for(size_t i = 0; i < towerBullets.size(); ++i) {
		if(towerBullets[i]->get_fly_dist() <= 0) {
			delete towerBullets[i];
			towerBullets.erase(towerBullets.begin() + i);
			--i;
		}
	}
}

void OperationCenter::_update_monster_towerBullet() {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<Monster*> &monsters = DC->monsters;
	std::vector<Bullet*> &towerBullets = DC->towerBullets;
	for(size_t i = 0; i < monsters.size(); ++i) {
		for(size_t j = 0; j < towerBullets.size(); ++j) {
			// Check if the bullet overlaps with the monster.
			if(monsters[i]->shape->overlap(*(towerBullets[j]->shape))) {
				// Reduce the HP of the monster. Delete the bullet.
				monsters[i]->HP -= towerBullets[j]->get_dmg();
				delete towerBullets[j];
				towerBullets.erase(towerBullets.begin() + j);
				--j;
			}
		}
	}
}

void OperationCenter::_update_monster_player() {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<Monster*> &monsters = DC->monsters;
	Player *&player = DC->player;
	for(size_t i = 0; i < monsters.size(); ++i) {
		// Check if the monster is killed.
		if(monsters[i]->HP <= 0) {
			// Monster gets killed. Player receives money.
			player->coin += monsters[i]->get_money();
			delete monsters[i];
			monsters.erase(monsters.begin() + i);
			--i;
			// Since the current monsster is killed, we can directly proceed to next monster.
			break;
		}
		// Check if the monster reaches the end.
		if(monsters[i]->get_path().empty()) {
			delete monsters[i];
			monsters.erase(monsters.begin() + i);
			player->take_damage(10);
			--i;
		}
	}
}

void OperationCenter::draw() {
	_draw_monster();
	_draw_tower();
	_draw_towerBullet();
	_draw_attackSource();
	_draw_flappyAttack();
	_draw_enemyBullet();
}

void OperationCenter::_draw_monster() {
	std::vector<Monster*> &monsters = DataCenter::get_instance()->monsters;
	for(Monster *monster : monsters)
		monster->draw();
}

void OperationCenter::_draw_tower() {
	std::vector<Tower*> &towers = DataCenter::get_instance()->towers;
	for(Tower *tower : towers)
		tower->draw();
}

void OperationCenter::_draw_towerBullet() {
	std::vector<Bullet*> &towerBullets = DataCenter::get_instance()->towerBullets;
	for(Bullet *towerBullet : towerBullets)
		towerBullet->draw();
}

void OperationCenter::_draw_attackSource() {
	std::vector<AttackSource*> &sources =
		DataCenter::get_instance()->attackSources;
	for(AttackSource *source : sources)
		source->draw();
}

void OperationCenter::_draw_flappyAttack() {
	std::vector<FlappyAttack*> &attacks =
		DataCenter::get_instance()->flappyAttacks;
	for(FlappyAttack *attack : attacks)
		attack->draw();
}

void OperationCenter::_draw_enemyBullet() {
	std::vector<EnemyBullet*> &enemyBullets = DataCenter::get_instance()->enemyBullets;
	for(EnemyBullet *enemyBullet : enemyBullets)
		enemyBullet->draw();
}
