#include "LevelDesignerPage.h"
#include "../ui/Button.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/ImageCenter.h"
#include "../data/GIFCenter.h"
#include "../algif5/algif.h"
#include "../Player.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include "../ui/SharpTextRedirect.h"

namespace {
	constexpr double preview_left = 260.0;
	constexpr double preview_top = 130.0;
	constexpr double preview_right = 540.0;
	constexpr double preview_bottom = 250.0;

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

	void draw_bitmap_contained(
		ALLEGRO_BITMAP *bitmap,
		double left,
		double top,
		double right,
		double bottom
	) {
		if(!bitmap) return;
		const double source_width = al_get_bitmap_width(bitmap);
		const double source_height = al_get_bitmap_height(bitmap);
		if(source_width <= 0 || source_height <= 0) return;
		const double scale = std::min(
			(right - left) / source_width,
			(bottom - top) / source_height);
		const double width = source_width * scale;
		const double height = source_height * scale;
		al_draw_scaled_bitmap(
			bitmap,
			0, 0, source_width, source_height,
			(left + right - width) / 2.0,
			(top + bottom - height) / 2.0,
			width, height, 0);
	}

	void draw_attack_preview(CustomAttackType type) {
		ImageCenter *IC = ImageCenter::get_instance();
		GIFCenter *GIFC = GIFCenter::get_instance();
		FontCenter *FC = FontCenter::get_instance();
		const double center_x = (preview_left + preview_right) / 2.0;
		const double center_y = (preview_top + preview_bottom) / 2.0;
		al_draw_filled_rectangle(
			preview_left, preview_top, preview_right, preview_bottom,
			al_map_rgb(12, 18, 28));
		al_draw_rectangle(
			preview_left, preview_top, preview_right, preview_bottom,
			al_map_rgb(125, 170, 210), 2);

		switch(type) {
			case CustomAttackType::CODE:
				al_draw_text(
					FC->cascadia_mono[FontSize::SMALL],
					al_map_rgb(125, 235, 190),
					center_x, center_y - 10,
					ALLEGRO_ALIGN_CENTRE,
					"std::cout << \"attack\";");
				break;
			case CustomAttackType::FLAPPY: {
				ALLEGRO_BITMAP *left = IC->get(
					"./assets/image/attacks/flappy-code-left.png");
				ALLEGRO_BITMAP *right = IC->get(
					"./assets/image/attacks/flappy-code-right.png");
				draw_bitmap_contained(left, 275, 140, 390, 245);
				draw_bitmap_contained(right, 410, 140, 525, 245);
				break;
			}
			case CustomAttackType::FLOWER_BONUS: {
				constexpr double pi = 3.14159265358979323846;
				for(int i = 0; i < 12; ++i) {
					const double angle = i * 2.0 * pi / 12.0;
					al_draw_filled_circle(
						center_x + std::cos(angle) * 48.0,
						center_y + std::sin(angle) * 48.0,
						7.0, al_map_rgb(235, 85, 105));
				}
				al_draw_filled_circle(
					center_x, center_y, 6.0, al_map_rgb(255, 215, 70));
				break;
			}
			case CustomAttackType::BONUS: {
				al_draw_filled_circle(
					center_x, center_y, 38.0, al_map_rgb(35, 95, 65));
				al_draw_circle(
					center_x, center_y, 38.0,
					al_map_rgb(80, 255, 120), 4.0);
				al_draw_text(
					FC->cascadia_mono[FontSize::MEDIUM],
					al_map_rgb(80, 255, 120),
					center_x, center_y - 13,
					ALLEGRO_ALIGN_CENTRE, "+GRADE");
				break;
			}
			case CustomAttackType::SURROUND: {
				constexpr double pi = 3.14159265358979323846;
				al_draw_filled_rectangle(
					center_x - 6, center_y - 6,
					center_x + 6, center_y + 6,
					al_map_rgb(255, 55, 75));
				for(int i = 0; i < 12; ++i) {
					const double angle = i * 2.0 * pi / 12.0;
					const double x = center_x + std::cos(angle) * 75.0;
					const double y = center_y + std::sin(angle) * 48.0;
					al_draw_text(
						FC->cascadia_mono[FontSize::SMALL],
						al_map_rgb(205, 240, 255),
						x, y - 6, ALLEGRO_ALIGN_CENTRE,
						i % 2 == 0 ? "if" : "++");
					al_draw_line(
						x, y, center_x, center_y,
						al_map_rgba(115, 190, 235, 105), 1);
				}
				break;
			}
			case CustomAttackType::BOUNCING_CAT: {
				ALGIF_ANIMATION *animation = GIFC->get(
					"./assets/image/hazards/spinning-cat-transparent.gif");
				ALLEGRO_BITMAP *frame = animation
					? algif_get_bitmap(animation, al_get_time())
					: nullptr;
				draw_bitmap_contained(frame, 325, 135, 475, 248);
				break;
			}
			case CustomAttackType::BUS:
				draw_bitmap_contained(
					IC->get("./assets/image/vehicles/bus-top-down.png"),
					315, 135, 485, 248);
				break;
			case CustomAttackType::ANCIENT_MAGIC:
				al_draw_filled_circle(
					center_x, center_y, 55.0, al_map_rgba(255, 35, 45, 55));
				al_draw_circle(
					center_x, center_y, 55.0, al_map_rgba(255, 70, 80, 220), 5);
				al_draw_circle(
					center_x, center_y, 38.0, al_map_rgba(255, 130, 140, 180), 2);
				break;
			case CustomAttackType::IMPOSTER:
				draw_bitmap_contained(
					IC->get("./assets/image/hazards/imposter.png"),
					340, 135, 460, 248);
				break;
			case CustomAttackType::SWEEP:
				al_draw_filled_circle(295, center_y, 12, al_map_rgb(255, 215, 95));
				for(int i = -3; i <= 3; ++i)
					al_draw_line(
						305, center_y,
						500, center_y + i * 17,
						al_map_rgb(115, 210, 255), 3);
				break;
			case CustomAttackType::COUNT:
				break;
		}
	}
}

LevelDesignerPage::LevelDesignerPage() :
	selected_level(0),
	selected_attack(0),
	dirty(false),
	play_requested(false),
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
	back_button = make_button(65, 30, 105, 40, "BACK", small, primary);
	save_button = make_button(495, 550, 190, 44, "PLAY LEVEL", medium, green);
	add_level_button = make_button(675, 30, 135, 40, "+ LEVEL", small, green);
	delete_level_button = make_button(305, 550, 155, 44, "DELETE LEVEL", small, red);
	previous_level_button = make_button(125, 105, 105, 42, "< LEVEL", small, primary);
	next_level_button = make_button(675, 105, 105, 42, "LEVEL >", small, primary);
	duration_down_button = make_button(450, 400, 48, 38, "-", medium, primary);
	duration_up_button = make_button(385, 400, 48, 38, "+", medium, primary);
	previous_attack_button = make_button(100, 190, 58, 52, "<", medium, primary);
	next_attack_button = make_button(700, 190, 58, 52, ">", medium, primary);
	toggle_attack_button = make_button(400, 300, 240, 46, "ENABLE ATTACK", small, green);
	more_often_button = make_button(385, 350, 48, 38, "+", medium, primary);
	less_often_button = make_button(450, 350, 48, 38, "-", medium, primary);
	amount_up_button = make_button(385, 450, 48, 38, "+", medium, primary);
	amount_down_button = make_button(450, 450, 48, 38, "-", medium, primary);
	exam_up_button = make_button(385, 500, 48, 38, "+", medium, primary);
	exam_down_button = make_button(450, 500, 48, 38, "-", medium, primary);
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
	amount_up_button->set_enabled(has_level);
	amount_down_button->set_enabled(has_level);
	exam_up_button->set_enabled(has_level);
	exam_down_button->set_enabled(has_level);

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
	if(save_button->update() && save()) play_requested = true;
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
		if(attack && amount_up_button->update()) {
			attack->amount = std::min(8, attack->amount + 1);
			mark_changed();
		}
		if(attack && amount_down_button->update()) {
			attack->amount = std::max(1, attack->amount - 1);
			mark_changed();
		}
		if(exam_up_button->update()) {
			level->initial_past_exams = std::min(
				Player::max_past_exams,
				level->initial_past_exams + 1);
			mark_changed();
		}
		if(exam_down_button->update()) {
			level->initial_past_exams = std::max(
				0, level->initial_past_exams - 1);
			mark_changed();
		}
	}
	update_enabled_states();
	return false;
}

bool
LevelDesignerPage::consume_play_request(
	CustomLevelDefinition &definition
) {
	if(!play_requested) return false;
	play_requested = false;
	const auto *level = current_level();
	if(!level) return false;
	definition = *level;
	return true;
}

void
LevelDesignerPage::draw() const {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *small = FC->courier_new[FontSize::SMALL];
	ALLEGRO_FONT *medium = FC->courier_new[FontSize::MEDIUM];
	ALLEGRO_FONT *large = FC->caviar_dreams[FontSize::MEDIUM];

	al_clear_to_color(al_map_rgb(13, 18, 30));
	al_draw_filled_rectangle(50, 72, 750, 515, al_map_rgb(24, 32, 50));
	al_draw_rectangle(50, 72, 750, 515, al_map_rgb(115, 175, 235), 2);
	al_draw_text(large, al_map_rgb(245, 220, 120), 400, 15,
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
	amount_up_button->draw();
	amount_down_button->draw();
	exam_up_button->draw();
	exam_down_button->draw();

	const auto *level = current_level();
	if(!level) {
		al_draw_text(medium, al_map_rgb(210, 220, 235),
			DC->window_width / 2.0, 240, ALLEGRO_ALIGN_CENTRE,
			"NO LEVEL DATA");
	} else {
		al_draw_textf(medium, al_map_rgb(235, 245, 255), 400, 88,
			ALLEGRO_ALIGN_CENTRE, "LEVEL %d",
			static_cast<int>(selected_level + 1));
		const auto *attack = current_attack();
		if(attack) {
			draw_attack_preview(attack->type);
			const ALLEGRO_COLOR attack_color = attack->enabled
				? al_map_rgb(120, 255, 175)
				: al_map_rgb(255, 145, 145);
			al_draw_textf(small, al_map_rgb(150, 190, 225), 400, 112,
				ALLEGRO_ALIGN_CENTRE, "ATTACK %d / %d",
				static_cast<int>(selected_attack + 1),
				static_cast<int>(level->attacks.size()));
			al_draw_text(medium, attack_color, 400, 255,
				ALLEGRO_ALIGN_CENTRE,
				LevelDesignConfig::attack_name(attack->type));

			al_draw_text(small, al_map_rgb(210, 220, 235), 205, 340,
				ALLEGRO_ALIGN_LEFT,
				attack->type == CustomAttackType::IMPOSTER
					? "FIRST SPAWN DELAY"
					: "FREQUENCY");
			al_draw_textf(small, al_map_rgb(225, 230, 240), 535, 340,
				ALLEGRO_ALIGN_LEFT, "EVERY %.1f SECOND(S)",
				attack->interval_seconds);
		}

		al_draw_text(small, al_map_rgb(210, 220, 235), 205, 390,
			ALLEGRO_ALIGN_LEFT, "LEVEL TIME");
		al_draw_textf(small, al_map_rgb(225, 230, 240), 535, 390,
			ALLEGRO_ALIGN_LEFT, "%.0f SECOND(S)", level->duration_seconds);
		if(attack) {
			al_draw_text(small, al_map_rgb(210, 220, 235), 205, 440,
				ALLEGRO_ALIGN_LEFT, "AMOUNT");
			al_draw_textf(small, al_map_rgb(225, 230, 240), 535, 440,
				ALLEGRO_ALIGN_LEFT, "%d PER WAVE", attack->amount);
		}
		al_draw_text(small, al_map_rgb(210, 220, 235), 205, 490,
			ALLEGRO_ALIGN_LEFT, "STARTING PAST EXAMS");
		al_draw_textf(small, al_map_rgb(225, 230, 240), 535, 490,
			ALLEGRO_ALIGN_LEFT, "%d / %d",
			level->initial_past_exams, Player::max_past_exams);
	}

	al_draw_text(small,
		dirty ? al_map_rgb(255, 190, 95) : al_map_rgb(120, 235, 170),
		DC->window_width / 2.0, 580, ALLEGRO_ALIGN_CENTRE,
		status_message.c_str());
}
