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
}

void
Hero::draw() {
	if(!shape) return;
	DataCenter *DC = DataCenter::get_instance();
	if(DC->player->is_san_invincible() &&
		(DC->player->get_san_invincible_counter() / 4) % 2 == 0)
		return;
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

	const double half_size = sprite_size / 2.0;
	x = std::clamp(x, half_size, DC->game_field_width - half_size);
	y = std::clamp(y, half_size, DC->game_field_height - half_size);
	shape->update_center_x(x);
	shape->update_center_y(y);
}
