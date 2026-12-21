#include "OperationCenter.h"
#include "DataCenter.h"
#include "../Player.h"
#include "../main_character.h"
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
	_update_flappyAttack();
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

void OperationCenter::_update_textBullet() {
	DataCenter *DC = DataCenter::get_instance();
	for(size_t i = 0; i < DC->textBullets.size();) {
		TextBullet *bullet = DC->textBullets[i];
		bullet->update();

		if(DC->hero && DC->hero->shape &&
			DC->hero->shape->overlap(*bullet->shape)) {
			// Bonus bullets are pickups, so damage/exam invincibility must not
			// prevent the player from collecting them.
			if(bullet->get_effect() == TextBulletEffect::HEAL_HP) {
				DC->player->heal(bullet->get_damage());
			} else if(!DC->player->is_damage_invincible()) {
				DC->player->emotional_damage(bullet->get_damage());
			}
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
	_draw_flappyAttack();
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

void OperationCenter::_draw_flappyAttack() {
	std::vector<FlappyAttack*> &attacks =
		DataCenter::get_instance()->flappyAttacks;
	for(FlappyAttack *attack : attacks)
		attack->draw();
}

void OperationCenter::_draw_textBullet() {
	std::vector<TextBullet*> &bullets =
		DataCenter::get_instance()->textBullets;
	for(TextBullet *bullet : bullets)
		bullet->draw();
}
