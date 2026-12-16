#include "main_character.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "Player.h"
#include "shapes/Rectangle.h"
#include <algorithm>
#include <allegro5/allegro.h>

namespace HeroSetting {
	static constexpr char image_paths[static_cast<std::size_t>(HeroState::HERO_STATE_MAX)][40] = {
		"./assets/image/Hero/normal.png",
		"./assets/image/Hero/broken.png"
	};
}

void
Hero::init() {
	ImageCenter *IC = ImageCenter::get_instance();
	for(std::size_t i = 0; i < images.size(); ++i)
		images[i] = IC->get(HeroSetting::image_paths[i]);

	DataCenter *DC = DataCenter::get_instance();
	const double center_x = DC->game_field_width / 2.0;
	const double center_y = DC->game_field_height / 2.0;
	const double half_hitbox = hitbox_size / 2.0;
	shape.reset(new Rectangle{
		center_x - half_hitbox,
		center_y - half_hitbox,
		center_x + half_hitbox,
		center_y + half_hitbox
	});
	reset_movement_bounds();
}

void
Hero::set_movement_bounds(double left, double top, double right, double bottom) {
	const double half_size = sprite_size / 2.0;
	movement_left = std::min(left, right) + half_size;
	movement_top = std::min(top, bottom) + half_size;
	movement_right = std::max(left, right) - half_size;
	movement_bottom = std::max(top, bottom) - half_size;
	if(!shape) return;
	shape->update_center_x(std::clamp(
		shape->center_x(), movement_left, movement_right));
	shape->update_center_y(std::clamp(
		shape->center_y(), movement_top, movement_bottom));
}

void
Hero::reset_movement_bounds() {
	DataCenter *DC = DataCenter::get_instance();
	set_movement_bounds(
		0.0, 0.0,
		static_cast<double>(DC->game_field_width),
		static_cast<double>(DC->game_field_height));
}

void
Hero::draw() {
	if(!shape) return;
	DataCenter *DC = DataCenter::get_instance();
	if(DC->player->is_damage_invincible() &&
		(DC->player->get_damage_invincible_counter() / 4) % 2 == 0)
		return;
	draw_without_damage_flash();
}

void
Hero::draw_without_damage_flash() {
	if(!shape) return;
	ALLEGRO_BITMAP *image = images[static_cast<std::size_t>(state)];
	if(!image) return;

	al_draw_scaled_bitmap(
		image,
		0, 0,
		al_get_bitmap_width(image), al_get_bitmap_height(image),
		shape->center_x() - sprite_size / 2.0,
		shape->center_y() - sprite_size / 2.0,
		sprite_size, sprite_size,
		0);
}

void
Hero::update() {
	if(!shape) return;
	DataCenter *DC = DataCenter::get_instance();
	double x = shape->center_x();
	double y = shape->center_y();
	double dx = 0.0;
	double dy = 0.0;

	if(DC->key_state[ALLEGRO_KEY_W]) dy -= step;
	if(DC->key_state[ALLEGRO_KEY_S]) dy += step;
	if(DC->key_state[ALLEGRO_KEY_A]) dx -= step;
	if(DC->key_state[ALLEGRO_KEY_D]) dx += step;
	if(DC->player->controls_inverted()) {
		dx = -dx;
		dy = -dy;
	}
	x += dx;
	y += dy;

	x = std::clamp(x, movement_left, movement_right);
	y = std::clamp(y, movement_top, movement_bottom);
	shape->update_center_x(x);
	shape->update_center_y(y);
}
