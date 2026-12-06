#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include "UI.h"
#include <string>

class VideoPlayer;
class Button;
class LevelDesignerPage;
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
		START, // -> PREPARATION, VIDEO
		LEVEL_DESIGNER, // -> START
		LEVEL, // -> PREPARATION, END
		PREPARATION, // -> LEVEL, VIDEO
		VIDEO, // -> previous state
		END
	};
	enum class END_RESULT {
		WIN,
		SAN_LOSE,
		NOT_ENOUGH_SCORE
	};
	STATE state;
	STATE state_after_video;
	END_RESULT end_result = END_RESULT::SAN_LOSE;
	ALLEGRO_EVENT event;
	ALLEGRO_BITMAP *game_icon;
	ALLEGRO_BITMAP *background;
	ALLEGRO_BITMAP *start_background;
	ALGIF_ANIMATION *start_title_gif;
private:
	ALLEGRO_DISPLAY *display;
	ALLEGRO_BITMAP *virtual_canvas;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;
	UI *ui;
	Button *start_button;
	Button *level_designer_button;
	Button *settings_button;
	Button *resume_button;
	Button *volume_down_button;
	Button *volume_up_button;
	Button *exit_game_button;
	Button *buy_san_button;
	Button *buy_exam_button;
	Button *next_level_button;
	Button *restart_button;
	LevelDesignerPage *level_designer_page;
	bool settings_menu_open;
	VideoPlayer *video_player;
	VideoPlayer *level_background_video;
	ALLEGRO_SAMPLE_INSTANCE *start_music;
	ALLEGRO_SAMPLE_INSTANCE *level_music;
	double render_scale;
	double viewport_x;
	double viewport_y;

	void finish_video();
	void restart_game();
	void sync_level_background_video();
	void draw_san_effects();
};

#endif
