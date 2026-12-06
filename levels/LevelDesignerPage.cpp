#include "LevelDesignerPage.h"
#include "../ui/Button.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../Player.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include "../ui/SharpTextRedirect.h"

namespace {
	std::unique_ptr<Button> make_button(
		double x,
		double y,
		double width,
		double height,
		const std::string &text,
		ALLEGRO_FONT *font,
		const ButtonColors &colors
	) {
		return std::make_unique<Button>(
			Point{x, y}, width, height, ButtonShape::RECTANGLE,
			text, font, colors);
	}
}

LevelDesignerPage::LevelDesignerPage() :
	selected_level(0),
	selected_attack(0),
	dirty(false),
	status_message("READY")
{
	FontCenter *FC = FontCenter::get_instance();
	ButtonColors primary;
	primary.normal = al_map_rgb(42, 67, 105);
	primary.hover = al_map_rgb(65, 105, 165);
	primary.pressed = al_map_rgb(34, 52, 82);
	primary.border = al_map_rgb(160, 210, 255);
	primary.text = al_map_rgb(245, 250, 255);

	ButtonColors green = primary;
	green.normal = al_map_rgb(35, 100, 70);
	green.hover = al_map_rgb(55, 150, 100);
	green.border = al_map_rgb(150, 255, 195);

	ButtonColors red = primary;
	red.normal = al_map_rgb(110, 40, 48);
	red.hover = al_map_rgb(170, 58, 65);
	red.border = al_map_rgb(255, 165, 170);

	ALLEGRO_FONT *small = FC->courier_new[FontSize::SMALL];
	ALLEGRO_FONT *medium = FC->courier_new[FontSize::MEDIUM];
	back_button = make_button(65, 35, 105, 42, "BACK", small, primary);
	save_button = make_button(610, 35, 105, 42, "SAVE", small, green);
	add_level_button = make_button(475, 35, 145, 42, "ADD LEVEL", small, green);
	delete_level_button = make_button(690, 105, 150, 42, "DELETE LEVEL", small, red);
	previous_level_button = make_button(125, 105, 115, 42, "< LEVEL", small, primary);
	next_level_button = make_button(525, 105, 115, 42, "LEVEL >", small, primary);
	duration_down_button = make_button(250, 170, 55, 38, "-", medium, primary);
	duration_up_button = make_button(550, 170, 55, 38, "+", medium, primary);
	previous_attack_button = make_button(155, 265, 70, 42, "<", medium, primary);
	next_attack_button = make_button(645, 265, 70, 42, ">", medium, primary);
	toggle_attack_button = make_button(400, 330, 230, 48, "ENABLE ATTACK", small, green);
	more_often_button = make_button(260, 415, 170, 44, "MORE OFTEN", small, primary);
	less_often_button = make_button(540, 415, 170, 44, "LESS OFTEN", small, primary);
	update_enabled_states();
}

LevelDesignerPage::~LevelDesignerPage() = default;

CustomLevelDefinition *
LevelDesignerPage::current_level() {
	auto &config = LevelDesignConfig::instance();
	if(selected_level >= config.editable_level_count()) return nullptr;
	return &config.editable_level(selected_level);
}

const CustomLevelDefinition *
LevelDesignerPage::current_level() const {
	const auto &config = LevelDesignConfig::instance();
	if(selected_level >= config.editable_level_count()) return nullptr;
	return &config.editable_level(selected_level);
}

CustomAttackSetting *
LevelDesignerPage::current_attack() {
	auto *level = current_level();
	if(!level || selected_attack >= level->attacks.size()) return nullptr;
	return &level->attacks[selected_attack];
}

const CustomAttackSetting *
LevelDesignerPage::current_attack() const {
	const auto *level = current_level();
	if(!level || selected_attack >= level->attacks.size()) return nullptr;
	return &level->attacks[selected_attack];
}

void
LevelDesignerPage::mark_changed() {
	if(selected_level < LevelDesignConfig::built_in_level_count)
		LevelDesignConfig::instance().mark_built_in_override(
			static_cast<int>(selected_level + 1));
	dirty = true;
	status_message = "UNSAVED CHANGES";
}

bool
LevelDesignerPage::save() {
	if(LevelDesignConfig::instance().save()) {
		dirty = false;
		status_message = "SAVED TO assets/data/custom_levels.txt";
		return true;
	}
	status_message = "SAVE FAILED";
	return false;
}

void
LevelDesignerPage::update_enabled_states() {
	const bool has_level = current_level() != nullptr;
	const bool built_in = selected_level < LevelDesignConfig::built_in_level_count;
	delete_level_button->set_text(built_in ? "RESET LEVEL" : "DELETE LEVEL");
	delete_level_button->set_enabled(
		has_level && (!built_in || LevelDesignConfig::instance()
			.has_built_in_override(static_cast<int>(selected_level + 1))));
	previous_level_button->set_enabled(has_level && selected_level > 0);
	next_level_button->set_enabled(
		has_level && selected_level + 1 <
			LevelDesignConfig::instance().editable_level_count());
	duration_down_button->set_enabled(has_level);
	duration_up_button->set_enabled(has_level);
	previous_attack_button->set_enabled(has_level);
	next_attack_button->set_enabled(has_level);
	toggle_attack_button->set_enabled(has_level);
	more_often_button->set_enabled(has_level);
	less_often_button->set_enabled(has_level);

	const auto *attack = current_attack();
	if(attack)
		toggle_attack_button->set_text(
			attack->enabled ? "DISABLE ATTACK" : "ENABLE ATTACK");
}

bool
LevelDesignerPage::update() {
	DataCenter *DC = DataCenter::get_instance();
	const bool escape_pressed =
		DC->key_state[ALLEGRO_KEY_ESCAPE] &&
		!DC->prev_key_state[ALLEGRO_KEY_ESCAPE];
	if(back_button->update() || escape_pressed) {
		if(dirty) save();
		return true;
	}
	if(save_button->update()) save();
	if(add_level_button->update()) {
		LevelDesignConfig::instance().add_level();
		selected_level = LevelDesignConfig::instance().editable_level_count() - 1;
		selected_attack = 0;
		mark_changed();
	}
	if(delete_level_button->update() && current_level()) {
		auto &config = LevelDesignConfig::instance();
		if(selected_level < LevelDesignConfig::built_in_level_count) {
			config.reset_built_in_level(static_cast<int>(selected_level + 1));
			dirty = true;
			status_message = "BUILT-IN LEVEL RESET TO ORIGINAL CODE";
		} else {
			config.remove_level(
				selected_level - LevelDesignConfig::built_in_level_count);
			if(selected_level >= config.editable_level_count())
				selected_level = config.editable_level_count() - 1;
			dirty = true;
			status_message = "CUSTOM LEVEL DELETED";
		}
	}
	if(previous_level_button->update() && selected_level > 0)
		--selected_level;
	if(next_level_button->update() &&
		selected_level + 1 < LevelDesignConfig::instance().editable_level_count())
		++selected_level;

	auto *level = current_level();
	if(level) {
		if(duration_down_button->update()) {
			level->duration_seconds = std::max(10.0, level->duration_seconds - 5.0);
			mark_changed();
		}
		if(duration_up_button->update()) {
			level->duration_seconds = std::min(180.0, level->duration_seconds + 5.0);
			mark_changed();
		}
		if(previous_attack_button->update()) {
			selected_attack = selected_attack == 0
				? level->attacks.size() - 1
				: selected_attack - 1;
		}
		if(next_attack_button->update())
			selected_attack = (selected_attack + 1) % level->attacks.size();

		auto *attack = current_attack();
		if(attack && toggle_attack_button->update()) {
			attack->enabled = !attack->enabled;
			mark_changed();
		}
		if(attack && more_often_button->update()) {
			attack->interval_seconds = std::max(
				0.3, attack->interval_seconds - 0.1);
			mark_changed();
		}
		if(attack && less_often_button->update()) {
			attack->interval_seconds = std::min(
				30.0, attack->interval_seconds + 0.1);
			mark_changed();
		}
	}
	update_enabled_states();
	return false;
}

void
LevelDesignerPage::draw() const {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *small = FC->courier_new[FontSize::SMALL];
	ALLEGRO_FONT *medium = FC->courier_new[FontSize::MEDIUM];
	ALLEGRO_FONT *large = FC->caviar_dreams[FontSize::LARGE];

	al_clear_to_color(al_map_rgb(13, 18, 30));
	al_draw_filled_rectangle(85, 75, 715, 535, al_map_rgb(24, 32, 50));
	al_draw_rectangle(85, 75, 715, 535, al_map_rgb(115, 175, 235), 2);
	al_draw_text(large, al_map_rgb(245, 220, 120), 275, 15,
		ALLEGRO_ALIGN_CENTRE, "LEVEL DESIGNER");

	back_button->draw();
	save_button->draw();
	add_level_button->draw();
	delete_level_button->draw();
	previous_level_button->draw();
	next_level_button->draw();
	duration_down_button->draw();
	duration_up_button->draw();
	previous_attack_button->draw();
	next_attack_button->draw();
	toggle_attack_button->draw();
	more_often_button->draw();
	less_often_button->draw();

	const auto *level = current_level();
	if(!level) {
		al_draw_text(medium, al_map_rgb(210, 220, 235),
			DC->window_width / 2.0, 245, ALLEGRO_ALIGN_CENTRE,
			"NO CUSTOM LEVELS");
		al_draw_text(small, al_map_rgb(150, 190, 225),
			DC->window_width / 2.0, 285, ALLEGRO_ALIGN_CENTRE,
			"CLICK ADD LEVEL TO CREATE LEVEL 5");
	} else {
		const bool built_in =
			selected_level < LevelDesignConfig::built_in_level_count;
		al_draw_textf(medium, al_map_rgb(235, 245, 255), 325, 91,
			ALLEGRO_ALIGN_CENTRE, built_in ? "BUILT-IN LEVEL %d" : "CUSTOM LEVEL %d",
			built_in
				? static_cast<int>(selected_level + 1)
				: static_cast<int>(
					selected_level - LevelDesignConfig::built_in_level_count + 1));
		if(built_in)
			al_draw_text(small,
				LevelDesignConfig::instance().has_built_in_override(
					static_cast<int>(selected_level + 1))
					? al_map_rgb(255, 205, 115)
					: al_map_rgb(145, 210, 255),
				325, 125, ALLEGRO_ALIGN_CENTRE,
				LevelDesignConfig::instance().has_built_in_override(
					static_cast<int>(selected_level + 1))
					? "DESIGNER OVERRIDE ACTIVE"
					: "USING ORIGINAL LEVEL CODE");
		al_draw_textf(small, al_map_rgb(180, 215, 255), 400, 155,
			ALLEGRO_ALIGN_CENTRE, "DURATION: %.0f SECONDS",
			level->duration_seconds);

		const auto *attack = current_attack();
		if(attack) {
			const ALLEGRO_COLOR attack_color = attack->enabled
				? al_map_rgb(120, 255, 175)
				: al_map_rgb(255, 145, 145);
			al_draw_text(medium, attack_color, 400, 245,
				ALLEGRO_ALIGN_CENTRE,
				LevelDesignConfig::attack_name(attack->type));
			al_draw_textf(small, al_map_rgb(225, 230, 240), 400, 375,
				ALLEGRO_ALIGN_CENTRE, "FREQUENCY: EVERY %.1f SECONDS",
				attack->interval_seconds);
			if(attack->type == CustomAttackType::IMPOSTER)
				al_draw_text(small, al_map_rgb(255, 205, 120), 400, 445,
					ALLEGRO_ALIGN_CENTRE,
					"IMPOSTER USES THIS AS ITS FIRST SPAWN DELAY");
		}

		for(std::size_t i = 0; i < level->attacks.size(); ++i) {
			const auto &item = level->attacks[i];
			const float x = i < 4 ? 115.0f : 425.0f;
			const float y = 475.0f + static_cast<float>(i % 4) * 18.0f;
			al_draw_textf(small,
				item.enabled ? al_map_rgb(115, 235, 160) : al_map_rgb(135, 145, 160),
				x, y, ALLEGRO_ALIGN_LEFT, "%s  %s  %.1fs",
				i == selected_attack ? ">" : " ",
				LevelDesignConfig::attack_name(item.type),
				item.interval_seconds);
		}
	}

	al_draw_text(small,
		dirty ? al_map_rgb(255, 190, 95) : al_map_rgb(120, 235, 170),
		DC->window_width / 2.0, 565, ALLEGRO_ALIGN_CENTRE,
		status_message.c_str());
}
