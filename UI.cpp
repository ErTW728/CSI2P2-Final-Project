#include "UI.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include "Player.h"
#include "ui/SharpTextRedirect.h"

void
UI::init() {
}

void
UI::update() {
}

void
UI::draw() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	// HP is the player's score resource in this game.
	const int &player_HP = DC->player->HP;
	const int &player_SAN = DC->player->SAN;
	const int player_max_HP = DC->player->get_max_HP();
	const int player_max_SAN = DC->player->get_max_SAN();
	constexpr float hp_bar_x = 10;
	constexpr float san_bar_x = 10;
	constexpr float hp_bar_y = 10;
	constexpr float san_bar_y = hp_bar_y + 10 + 24;
	constexpr float hp_bar_width = 220;
	constexpr float san_bar_width = 220;
	constexpr float hp_bar_height = 24;
	constexpr float san_bar_height = 24;
	const float hp_ratio = static_cast<float>(player_HP) / player_max_HP;
	const float san_ratio = static_cast<float>(player_SAN) / player_max_SAN;
	al_draw_filled_rectangle(
		hp_bar_x, hp_bar_y,
		hp_bar_x + hp_bar_width, hp_bar_y + hp_bar_height,
		al_map_rgb(50, 50, 50));
	al_draw_filled_rectangle(
		hp_bar_x + 2, hp_bar_y + 2,
		hp_bar_x + 2 + (hp_bar_width - 4) * hp_ratio,
		hp_bar_y + hp_bar_height - 2,
		al_map_rgb(220, 30, 30));
	al_draw_rectangle(
		hp_bar_x, hp_bar_y,
		hp_bar_x + hp_bar_width, hp_bar_y + hp_bar_height,
		al_map_rgb(255, 255, 255), 2);
	al_draw_textf(
		FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
		hp_bar_x + hp_bar_width / 2, hp_bar_y + 2,
		ALLEGRO_ALIGN_CENTRE, "SCORE: %d / %d", player_HP, player_max_HP);
	al_draw_filled_rectangle(
		san_bar_x, san_bar_y,
		san_bar_x + san_bar_width, san_bar_y + san_bar_height,
		al_map_rgb(50, 50, 50));
	al_draw_filled_rectangle(
		san_bar_x + 2, san_bar_y + 2,
		san_bar_x + 2 + (san_bar_width - 4) * san_ratio,
		san_bar_y + san_bar_height - 2,
		al_map_rgb(135, 206, 235));
	al_draw_rectangle(
		san_bar_x, san_bar_y,
		san_bar_x + san_bar_width, san_bar_y + san_bar_height,
		al_map_rgb(255, 255, 255), 2);
	al_draw_textf(
		FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
		san_bar_x + san_bar_width / 2, san_bar_y + 2,
		ALLEGRO_ALIGN_CENTRE, "SAN: %d / %d", player_SAN, player_max_SAN);
	al_draw_textf(
		FC->courier_new[FontSize::SMALL], al_map_rgb(255, 225, 130),
		10, san_bar_y + san_bar_height + 8,
		ALLEGRO_ALIGN_LEFT, "TOKENS: %d   PAST EXAMS: %d / %d",
		DC->player->get_time_tokens(),
		DC->player->get_past_exams(),
		Player::max_past_exams);
	al_draw_textf(
		FC->courier_new[FontSize::SMALL], al_map_rgb(150, 225, 255),
		10, san_bar_y + san_bar_height + 28,
		ALLEGRO_ALIGN_LEFT, "SAN RESIST: %d%%",
		DC->player->get_san_damage_reduction_percent());
}
