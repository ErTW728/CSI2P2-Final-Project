#include "UI.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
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
	const int grade_index = DC->player->get_grade_index();
	const char *grade_label = DC->player->get_grade_label();
	const int sanity_index = DC->player->get_sanity_index();
	const char *sanity_emoji = DC->player->get_sanity_emoji();
	const ALLEGRO_COLOR grade_color = grade_index >= 7
		? al_map_rgb(70, 205, 115)
		: grade_index >= 4
			? al_map_rgb(225, 195, 55)
			: grade_index >= 1
				? al_map_rgb(235, 125, 45)
				: al_map_rgb(220, 35, 45);
	const ALLEGRO_COLOR sanity_color = sanity_index >= 4
		? al_map_rgb(95, 220, 200)
		: sanity_index >= 2
			? al_map_rgb(245, 180, 70)
			: al_map_rgb(225, 65, 95);
	al_draw_text(
		FC->courier_new[FontSize::SMALL], al_map_rgb(255, 255, 255),
		10, 10, ALLEGRO_ALIGN_LEFT, "GRADE");
	al_draw_text(
		FC->courier_new[FontSize::MEDIUM], grade_color,
		105, 3, ALLEGRO_ALIGN_LEFT, grade_label);
	al_draw_text(
		FC->courier_new[FontSize::SMALL], al_map_rgb(255, 255, 255),
		10, 45, ALLEGRO_ALIGN_LEFT, "SANITY");
	al_draw_text(
		FC->emoji[FontSize::LARGE], sanity_color,
		105, 30, ALLEGRO_ALIGN_LEFT, sanity_emoji);
	al_draw_textf(
		FC->courier_new[FontSize::SMALL], al_map_rgb(255, 225, 130),
		10, 82,
		ALLEGRO_ALIGN_LEFT, "TOKENS: %d   PAST EXAMS: %d / %d",
		DC->player->get_time_tokens(),
		DC->player->get_past_exams(),
		Player::max_past_exams);
	al_draw_textf(
		FC->courier_new[FontSize::SMALL], al_map_rgb(150, 225, 255),
		10, 102,
		ALLEGRO_ALIGN_LEFT, "SANITY STATE: %s",
		DC->player->get_sanity_name());
}
