#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include "UI.h"
#include "data/SaveGameManager.h"
#include <array>
#include <memory>
#include <string>

class VideoPlayer;
class Button;
class LevelDesignerPage;
class PreparationEvent;
class NarrationScreen;
struct ALGIF_ANIMATION;

/**
 * @brief Main class that runs the whole game.
 * @details All game procedures must be processed through this class.
 */
class Game
{
public:
	void execute();
public:
	Game(bool testMode = false);
	~Game();
	void game_init();
	bool game_update();
	void game_draw();
	bool play_video(const std::string &path);
private:
	/**
	 * @brief States of the game process in game_update.
	 * @see Game::game_update()
	 */
	enum class STATE {
		START, // -> NARRATION, VIDEO
		NARRATION, // -> PREPARATION
		DREAM_NARRATION, // -> PREPARATION_EVENT
		END_NARRATION, // -> END
		SAVE_SLOTS, // -> START, PREPARATION
		LEVEL_DESIGNER, // -> START
		LEVEL, // -> PREPARATION, END
		PREPARATION, // -> LEVEL, DREAM_NARRATION, VIDEO
		PREPARATION_EVENT, // -> PREPARATION, END
		VIDEO, // -> previous state
		END
	};
	enum class END_RESULT {
		WIN,
		SANITY_LOSE,
		FAILING_GRADE
	};
	STATE state;
	STATE state_after_video;
	STATE music_state;
	END_RESULT end_result = END_RESULT::SANITY_LOSE;
	ALLEGRO_EVENT event;
	ALLEGRO_BITMAP *game_icon;
	ALLEGRO_BITMAP *background;
	ALLEGRO_BITMAP *start_background;
	ALLEGRO_BITMAP *start_title_edition;
	ALLEGRO_BITMAP *shop_header;
	ALLEGRO_BITMAP *dream_app_label;
	ALLEGRO_BITMAP *rule_hero_image;
	ALLEGRO_BITMAP *rule_flappy_left_image;
	ALLEGRO_BITMAP *rule_flappy_right_image;
	ALLEGRO_BITMAP *rule_bus_image;
	ALLEGRO_BITMAP *rule_imposter_image;
	ALGIF_ANIMATION *start_title_gif;
	ALGIF_ANIMATION *rule_cat_animation;
private:
	ALLEGRO_DISPLAY *display;
	ALLEGRO_BITMAP *virtual_canvas;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;
	UI *ui;
	Button *start_button;
	Button *load_game_button;
	Button *level_designer_button;
	Button *developer_mode_button;
	Button *developer_grade_button;
	Button *developer_sanity_button;
	Button *developer_tokens_button;
	Button *developer_grade_down_button;
	Button *developer_grade_up_button;
	Button *developer_sanity_down_button;
	Button *developer_sanity_up_button;
	Button *developer_skip_button;
	Button *developer_collapse_button;
	Button *developer_expand_button;
	Button *developer_close_button;
	Button *settings_button;
	Button *resume_button;
	Button *volume_down_button;
	Button *volume_up_button;
	Button *help_button;
	Button *help_back_button;
	Button *help_previous_button;
	Button *help_next_button;
	Button *menu_button;
	Button *exit_game_button;
	Button *shop_app_button;
	Button *event_app_button;
	Button *shop_back_button;
	Button *buy_san_button;
	Button *buy_exam_button;
	Button *buy_clear_button;
	Button *next_level_button;
	Button *save_game_button;
	Button *restart_button;
	Button *save_slot_back_button;
	std::array<Button*, SaveGameManager::slot_count> save_slot_buttons;
	std::array<Button*, SaveGameManager::slot_count> delete_slot_buttons;
	std::array<SaveGameData, SaveGameManager::slot_count> save_slot_data;
	LevelDesignerPage *level_designer_page;
	std::unique_ptr<NarrationScreen> narration_screen;
	std::unique_ptr<PreparationEvent> preparation_event;
	bool settings_menu_open;
	bool settings_help_open;
	int help_page;
	bool dream_narration_shown;
	bool developer_mode_open;
	bool developer_panel_expanded;
	bool developer_lock_grade;
	bool developer_lock_sanity;
	bool developer_lock_tokens;
	bool shop_open;
	bool save_slot_write_mode;
	STATE save_slot_return_state;
	VideoPlayer *video_player;
	VideoPlayer *level_background_video;
	ALLEGRO_SAMPLE_INSTANCE *start_music;
	ALLEGRO_SAMPLE_INSTANCE *level_music;
	double render_scale;
	double viewport_x;
	double viewport_y;

	void finish_video();
	void begin_ending(END_RESULT result);
	void restart_game();
	void return_to_start_menu();
	void open_save_slots(bool write_mode, STATE return_state);
	void refresh_save_slots();
	void save_game_to_slot(int slot_index);
	void load_game_from_slot(int slot_index);
	void sync_level_background_video();
	void sync_music_for_state();
	void draw_san_effects();
	void draw_rule_book();
	void update_developer_mode();
	void draw_developer_mode();
	void skip_current_section();
};

#endif
