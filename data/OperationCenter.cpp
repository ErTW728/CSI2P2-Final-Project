#include "OperationCenter.h"
#include "DataCenter.h"
#include "../Player.h"
#include "../main_character.h"
#include "../bullets/AttackSource.h"
#include "../bullets/EnemyBullet.h"
#include "../bullets/TextBullet.h"
#include "../attacks/FlappyAttack.h"
#include "../attacks/BouncingCatAttack.h"
#include "../attacks/BusAttack.h"
#include "../attacks/AncientMagicAttack.h"
#include "../attacks/ImposterAttack.h"

OperationCenter::OperationCenter() {
}

OperationCenter::~OperationCenter() {
}

void OperationCenter::update() {
	// Update attack sources, then update their bullets.
	_update_attackSource();
	_update_flappyAttack();
	_update_enemyBullet();
	_update_textBullet();
	_update_bouncingCatAttack();
	_update_busAttack();
	_update_ancientMagicAttack();
	_update_imposterAttack();
}

void OperationCenter::_update_imposterAttack() {
	DataCenter *DC = DataCenter::get_instance();
	if(!DC->hero || !DC->hero->shape) return;
	const Point target{
		DC->hero->shape->center_x(),
		DC->hero->shape->center_y()};
	for(ImposterAttack *imposter : DC->imposterAttacks) {
		imposter->update(
			DC->FPS,
			target,
			DC->game_field_width,
			DC->game_field_height);
		if(imposter->can_damage() &&
			imposter->hits(*DC->hero->shape)) {
			DC->player->take_damage(imposter->get_damage());
			imposter->register_damage();
		}
	}
}

void OperationCenter::_update_ancientMagicAttack() {
	DataCenter *DC = DataCenter::get_instance();
	for(size_t i = 0; i < DC->ancientMagicAttacks.size();) {
		AncientMagicAttack *magic = DC->ancientMagicAttacks[i];
		magic->update();
		if(DC->hero && DC->hero->shape && magic->can_damage() &&
			!DC->player->is_damage_invincible() &&
			magic->hits(*DC->hero->shape)) {
			DC->player->emotional_damage(magic->get_san_damage());
			magic->register_damage();
		}
		if(magic->is_finished()) {
			delete magic;
			DC->ancientMagicAttacks.erase(
				DC->ancientMagicAttacks.begin() + i);
			continue;
		}
		++i;
	}
}

void OperationCenter::_update_busAttack() {
	DataCenter *DC = DataCenter::get_instance();
	for(size_t i = 0; i < DC->busAttacks.size();) {
		BusAttack *bus = DC->busAttacks[i];
		bus->update(DC->FPS);
		if(DC->hero && DC->hero->shape && bus->can_damage() &&
			bus->hits(*DC->hero->shape)) {
			DC->player->take_damage(bus->get_damage());
			bus->register_damage();
		}
		if(bus->is_outside(DC->game_field_width)) {
			delete bus;
			DC->busAttacks.erase(DC->busAttacks.begin() + i);
			continue;
		}
		++i;
	}
}

void OperationCenter::_update_bouncingCatAttack() {
	DataCenter *DC = DataCenter::get_instance();
	for(BouncingCatAttack *cat : DC->catAttacks) {
		cat->update(
			DC->FPS,
			DC->game_field_width,
			DC->game_field_height);
		if(DC->hero && DC->hero->shape && cat->can_damage() &&
			cat->hits(*DC->hero->shape)) {
			DC->player->take_damage(cat->get_damage());
			cat->register_damage();
		}
	}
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
		if(attack->is_outside(
			DC->game_field_width,
			DC->game_field_height)) {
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

void OperationCenter::_update_textBullet() {
	DataCenter *DC = DataCenter::get_instance();
	for(size_t i = 0; i < DC->textBullets.size();) {
		TextBullet *bullet = DC->textBullets[i];
		bullet->update();

		if(DC->hero && DC->hero->shape &&
			DC->hero->shape->overlap(*bullet->shape)) {
			if(bullet->get_effect() == TextBulletEffect::HEAL_HP)
				DC->player->heal(bullet->get_damage());
			else
				DC->player->emotional_damage(bullet->get_damage());
			delete bullet;
			DC->textBullets.erase(DC->textBullets.begin() + i);
			continue;
		}

		if(bullet->is_outside()) {
			delete bullet;
			DC->textBullets.erase(DC->textBullets.begin() + i);
			continue;
		}
		++i;
	}
}

void OperationCenter::draw() {
	_draw_attackSource();
	_draw_flappyAttack();
	_draw_enemyBullet();
	_draw_textBullet();
	_draw_bouncingCatAttack();
	_draw_busAttack();
	_draw_ancientMagicAttack();
	_draw_imposterAttack();
}

void OperationCenter::_draw_imposterAttack() {
	for(ImposterAttack *imposter :
		DataCenter::get_instance()->imposterAttacks)
		imposter->draw();
}

void OperationCenter::_draw_ancientMagicAttack() {
	for(AncientMagicAttack *magic :
		DataCenter::get_instance()->ancientMagicAttacks)
		magic->draw();
}

void OperationCenter::_draw_busAttack() {
	for(BusAttack *bus : DataCenter::get_instance()->busAttacks)
		bus->draw();
}

void OperationCenter::_draw_bouncingCatAttack() {
	for(BouncingCatAttack *cat : DataCenter::get_instance()->catAttacks)
		cat->draw();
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

void OperationCenter::_draw_textBullet() {
	std::vector<TextBullet*> &bullets =
		DataCenter::get_instance()->textBullets;
	for(TextBullet *bullet : bullets)
		bullet->draw();
}
