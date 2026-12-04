#include "Game.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/OperationCenter.h"
#include "data/SoundCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "data/GIFCenter.h"
#include "data/VideoCenter.h"
#include "Player.h"
#include "Level.h"
#include "ui/Button.h"
#include "video/VideoPlayer.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_acodec.h>
#include <vector>
#include <cstring>
#include <algorithm>
#include "main_character.h"

#ifdef _WIN32
#include <windows.h>
#endif

// fixed settings
constexpr char game_icon_img_path[] = "./assets/image/game_icon.png";
constexpr char game_start_sound_path[] = "./assets/sound/growl.wav";
constexpr char background_img_path[] = "./assets/image/StartBackground.jpg";
constexpr char start_background_img_path[] = "./assets/image/NTHU-gate.jpg";
constexpr char start_title_gif_path[] = "./assets/image/handwriting-jump.gif";
constexpr char level1_background_video_path[] = "./assets/video/level-background.ogv";
constexpr char background_sound_path[] = "./assets/sound/BackgroundMusic.ogg";
constexpr int display_width = 1728;
constexpr int display_height = 972;

/**
 * @brief Game entry.
 * @details The function processes all allegro events and update the event state to a generic data storage (i.e. DataCenter).
 * For timer event, the game_update and game_draw function will be called if and only if the current is timer.
 */
void
Game::execute() {
	DataCenter *DC = DataCenter::get_instance();
	// main game loop
	bool run = true;
	while(run) {
		// process all events here
		al_wait_for_event(event_queue, &event);
		switch(event.type) {
			case ALLEGRO_EVENT_TIMER: {
				ALLEGRO_KEYBOARD_STATE keyboard_state;
				al_get_keyboard_state(&keyboard_state);
				for(int keycode = 0; keycode < ALLEGRO_KEY_MAX; ++keycode)
					DC->key_state[keycode] = al_key_down(&keyboard_state, keycode);
#ifdef _WIN32
				// Read gameplay keys directly from Windows so IME cannot intercept them.
				DC->key_state[ALLEGRO_KEY_W] = (GetAsyncKeyState('W') & 0x8001) != 0;
				DC->key_state[ALLEGRO_KEY_A] = (GetAsyncKeyState('A') & 0x8001) != 0;
				DC->key_state[ALLEGRO_KEY_S] = (GetAsyncKeyState('S') & 0x8001) != 0;
				DC->key_state[ALLEGRO_KEY_D] = (GetAsyncKeyState('D') & 0x8001) != 0;
				DC->key_state[ALLEGRO_KEY_P] = (GetAsyncKeyState('P') & 0x8001) != 0;
				DC->key_state[ALLEGRO_KEY_ESCAPE] = (GetAsyncKeyState(VK_ESCAPE) & 0x8001) != 0;
#endif
				run &= game_update();
				game_draw();
				break;
			} case ALLEGRO_EVENT_DISPLAY_CLOSE: { // stop game
				run = false;
				break;
			} case ALLEGRO_EVENT_KEY_DOWN: {
				DC->key_state[event.keyboard.keycode] = true;
				break;
			} case ALLEGRO_EVENT_KEY_UP: {
				DC->key_state[event.keyboard.keycode] = false;
				break;
			} case ALLEGRO_EVENT_MOUSE_AXES: {
				DC->mouse.x = (event.mouse.x - viewport_x) / render_scale;
				DC->mouse.y = (event.mouse.y - viewport_y) / render_scale;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
				DC->mouse_state[event.mouse.button] = true;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_UP: {
				DC->mouse_state[event.mouse.button] = false;
				break;
			} default: break;
		}
	}
}

/**
 * @brief Initialize all allegro addons and the game body.
 * @details Only one timer is created since a game and all its data should be processed synchronously.
 */
Game::Game(bool testMode) {
	DataCenter *DC = DataCenter::get_instance();
	game_icon = nullptr;
	background = nullptr;
	start_background = nullptr;
	start_title_gif = nullptr;
	start_button = nullptr;
	video_player = nullptr;
	level_background_video = nullptr;
	state_after_video = STATE::START;
	display = nullptr;
	virtual_canvas = nullptr;
	timer = nullptr;
	event_queue = nullptr;
	render_scale = 1.0;
	viewport_x = 0;
	viewport_y = 0;
	GAME_ASSERT(al_init(), "failed to initialize allegro.");

	// initialize allegro addons
	bool addon_init = true;
	addon_init &= al_init_primitives_addon();
	addon_init &= al_init_font_addon();
	addon_init &= al_init_ttf_addon();
	addon_init &= al_init_image_addon();
	addon_init &= al_init_acodec_addon();
	GAME_ASSERT(addon_init, "failed to initialize allegro addons.");

	if(testMode) {
		debug_log("Game initialized in test mode.\n");
		return;
	}

	// initialize events
	bool event_init = true;
	event_init &= al_install_keyboard();
	event_init &= al_install_mouse();
	event_init &= al_install_audio();
	GAME_ASSERT(event_init, "failed to initialize allegro events.");
	GAME_ASSERT(al_init_video_addon(), "failed to initialize Allegro video addon.");

	// initialize game body
	GAME_ASSERT(
		timer = al_create_timer(1.0 / DC->FPS),
		"failed to create timer.");
	GAME_ASSERT(
		event_queue = al_create_event_queue(),
		"failed to create event queue.");
	al_set_new_display_flags(ALLEGRO_WINDOWED);
	GAME_ASSERT(
		display = al_create_display(display_width, display_height),
		"failed to create display.");
	ALLEGRO_MONITOR_INFO monitor_info;
	if(al_get_monitor_info(0, &monitor_info)) {
		const int monitor_width = monitor_info.x2 - monitor_info.x1;
		const int window_x = monitor_info.x1 + std::max(0, (monitor_width - display_width) / 2);
		al_set_window_position(display, window_x, monitor_info.y1);
	}
	GAME_ASSERT(
		virtual_canvas = al_create_bitmap(DC->window_width, DC->window_height),
		"failed to create virtual canvas.");
	const double scale_x = al_get_display_width(display) / static_cast<double>(DC->window_width);
	const double scale_y = al_get_display_height(display) / static_cast<double>(DC->window_height);
	render_scale = std::min(scale_x, scale_y);
	viewport_x = (al_get_display_width(display) - DC->window_width * render_scale) / 2.0;
	viewport_y = (al_get_display_height(display) - DC->window_height * render_scale) / 2.0;

	debug_log("Game initialized.\n");
	game_init();
}

/**
 * @brief Initialize all auxiliary resources.
 */
void
Game::game_init() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	GIFCenter *GIFC = GIFCenter::get_instance();
	// set window icon
	game_icon = IC->get(game_icon_img_path);
	al_set_display_icon(display, game_icon);

	// register events to event_queue
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_timer_event_source(timer));

	// init sound setting
	SC->init();

	// init font setting
	FC->init();

	ui = new UI();
	ui->init();
	ButtonColors start_button_colors;
	start_button_colors.normal = al_map_rgb(70, 70, 70);
	start_button_colors.hover = al_map_rgb(180, 50, 50);
	start_button_colors.pressed = al_map_rgb(130, 30, 30);
	start_button_colors.border = al_map_rgb(255, 255, 255);
	start_button_colors.text = al_map_rgb(255, 255, 255);
	start_button = new Button{
		Point{DC->window_width / 2.0, 380.0},
		200, 60,
		ButtonShape::RECTANGLE,
		"START",
		FC->caviar_dreams[FontSize::LARGE],
		start_button_colors};
	start_button->set_border_thickness(3);
	DC->level->init();
	DC->hero->init();

	// game start
	background = IC->get(background_img_path);
	start_background = IC->get(start_background_img_path);
	start_title_gif = GIFC->get(start_title_gif_path);
	debug_log("Game state: change to START\n");
	state = STATE::START;
	al_start_timer(timer);
}

/**
 * @brief The function processes all data update.
 * @details The behavior of the whole game body is determined by its state.
 * @return Whether the game should keep running (true) or reaches the termination criteria (false).
 * @see Game::STATE
 */
bool
Game::game_update() {
	DataCenter *DC = DataCenter::get_instance();
	OperationCenter *OC = OperationCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	VideoCenter *VC = VideoCenter::get_instance();
	static ALLEGRO_SAMPLE_INSTANCE *background = nullptr;
	VC->update();

	switch(state) {
		case STATE::START: {
			static bool level_loaded = false;
			static bool starting = false;
			static ALLEGRO_SAMPLE_INSTANCE *instance = nullptr;
			if(!level_loaded) {
				GAME_ASSERT(DC->level->switch_level(1), "failed to switch to level 1.");
				level_loaded = true;
			}

			const bool enter_pressed =
				DC->key_state[ALLEGRO_KEY_ENTER] &&
				!DC->prev_key_state[ALLEGRO_KEY_ENTER];
			const bool start_clicked = start_button->update();

			if(!starting && (enter_pressed || start_clicked)) {
				instance = SC->play(game_start_sound_path, ALLEGRO_PLAYMODE_ONCE);
				starting = true;
			}
			if(!starting && DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE])
				return false;

			if(starting && !SC->is_playing(instance)) {
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			}
			break;
		} case STATE::LEVEL: {
			static bool BGM_played = false;
			if(!BGM_played) {
				background = SC->play(background_sound_path, ALLEGRO_PLAYMODE_LOOP);
				BGM_played = true;
			}

			if(DC->key_state[ALLEGRO_KEY_P] && !DC->prev_key_state[ALLEGRO_KEY_P]) {
				SC->toggle_playing(background);
				if(level_background_video)
					level_background_video->set_paused(true);
				debug_log("<Game> state: change to PAUSE\n");
				state = STATE::PAUSE;
				break;
			}
			if(DC->player->is_dead() || DC->player->is_insane()) {
				SC->toggle_playing(background);
				end_result = END_RESULT::LOSE;
				debug_log("<Game> state: change to END (LOSE)\n");
				state = STATE::END;
				break;
			}
			if(DC->level->remain_monsters() == 0 && DC->monsters.size() == 0) {
				SC->toggle_playing(background);
				if(DC->level->has_next_level()) {
					DC->level->enter_preparation();
					debug_log("<Game> state: change to PREPARATION\n");
					state = STATE::PREPARATION;
				} else {
					end_result = END_RESULT::WIN;
					debug_log("<Game> state: change to END (WIN)\n");
					state = STATE::END;
				}
				break;
			}
			break;
		} case STATE::PREPARATION: {
			if(DC->key_state[ALLEGRO_KEY_ENTER] &&
				!DC->prev_key_state[ALLEGRO_KEY_ENTER]) {
				GAME_ASSERT(DC->level->next_level(), "failed to switch to next level.");
				SC->toggle_playing(background);
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			}
			if(DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE])
				return false;
			break;
		} case STATE::VIDEO: {
			const bool skip_video =
				(DC->key_state[ALLEGRO_KEY_ENTER] &&
					!DC->prev_key_state[ALLEGRO_KEY_ENTER]) ||
				(DC->key_state[ALLEGRO_KEY_ESCAPE] &&
					!DC->prev_key_state[ALLEGRO_KEY_ESCAPE]);
			if(skip_video || video_player->is_finished())
				finish_video();
			break;
		} case STATE::PAUSE: {
			if(DC->key_state[ALLEGRO_KEY_P] && !DC->prev_key_state[ALLEGRO_KEY_P]) {
				SC->toggle_playing(background);
				if(level_background_video)
					level_background_video->set_paused(false);
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			}
			break;
		} case STATE::END: {
			if(DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE])
				return false;
			break;
		}
	}
	sync_level_background_video();
	if(state == STATE::START) {
		SC->update();
	} else if(state == STATE::LEVEL) {
		DC->player->update();

		SC->update();
		ui->update();
		DC->hero->update();
		DC->level->update();
		OC->update();
	}
	// game_update is finished. The states of current frame will be previous states of the next frame.
	memcpy(DC->prev_key_state, DC->key_state, sizeof(DC->key_state));
	memcpy(DC->prev_mouse_state, DC->mouse_state, sizeof(DC->mouse_state));
	return true;
}

/**
 * @brief Draw the whole game and objects.
 */
void
Game::game_draw() {
	DataCenter *DC = DataCenter::get_instance();
	OperationCenter *OC = OperationCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();

	// Draw the game at its original 800x600 virtual resolution.
	al_set_target_bitmap(virtual_canvas);
	// Flush the screen first.
	al_clear_to_color(al_map_rgb(100, 100, 100));
	if(state != STATE::END) {
		// background
		if(level_background_video &&
			(state == STATE::LEVEL || state == STATE::PAUSE) &&
			DC->level->current_level() == 1) {
			level_background_video->draw(
				0, 0,
				DC->game_field_length,
				DC->game_field_length);
		} else {
			al_draw_bitmap(background, 0, 0, 0);
		}
		if(DC->game_field_length < DC->window_width)
			al_draw_filled_rectangle(
				DC->game_field_length, 0,
				DC->window_width, DC->window_height,
				al_map_rgb(100, 100, 100));
		if(DC->game_field_length < DC->window_height)
			al_draw_filled_rectangle(
				0, DC->game_field_length,
				DC->window_width, DC->window_height,
				al_map_rgb(100, 100, 100));
		// user interface
		if(state == STATE::LEVEL || state == STATE::PAUSE) {
			DC->level->draw();
			ui->draw();
			OC->draw();
			DC->hero->draw();
		}
	}
	switch(state) {
		case STATE::START: {
			// Fill the screen without distorting the start image. The wider part
			// of the source image is cropped equally from both sides.
			if(start_background) {
				const double image_width = al_get_bitmap_width(start_background);
				const double image_height = al_get_bitmap_height(start_background);
				const double target_ratio =
					static_cast<double>(DC->window_width) / DC->window_height;
				const double image_ratio = image_width / image_height;
				double source_x = 0;
				double source_y = 0;
				double source_width = image_width;
				double source_height = image_height;

				if(image_ratio > target_ratio) {
					source_width = image_height * target_ratio;
					source_x = (image_width - source_width) / 2.0;
				} else {
					source_height = image_width / target_ratio;
					source_y = (image_height - source_height) / 2.0;
				}

				al_draw_scaled_bitmap(
					start_background,
					source_x, source_y, source_width, source_height,
					0, 0, DC->window_width, DC->window_height,
					0);
			}
			if(start_title_gif) {
				constexpr double title_width = 650;
				constexpr double title_height = 327;
				constexpr double title_x = 75;
				constexpr double title_y = 15;
				ALLEGRO_BITMAP *title_frame =
					algif_get_bitmap(start_title_gif, al_get_time());
				if(title_frame) {
					al_draw_scaled_bitmap(
						title_frame,
						0, 0,
						al_get_bitmap_width(title_frame),
						al_get_bitmap_height(title_frame),
						title_x, title_y,
						title_width, title_height,
						0);
				}
			}
			start_button->draw();
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
				DC->window_width / 2., 450,
				ALLEGRO_ALIGN_CENTRE, "ENTER / CLICK TO START");
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(210, 210, 210),
				DC->window_width / 2., 485,
				ALLEGRO_ALIGN_CENTRE, "ESC TO EXIT");
			break;
		} case STATE::LEVEL: {
			break;
		} case STATE::PREPARATION: {
			al_draw_filled_rectangle(
				0, 0, DC->window_width, DC->window_height,
				al_map_rgba(0, 0, 0, 180));
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE], al_map_rgb(255, 220, 100),
				DC->window_width / 2., 155,
				ALLEGRO_ALIGN_CENTRE, "PREPARATION");
			al_draw_textf(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
				DC->window_width / 2., 250,
				ALLEGRO_ALIGN_CENTRE, "LEVEL %d CLEARED", DC->level->current_level());
			al_draw_textf(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(200, 220, 255),
				DC->window_width / 2., 295,
				ALLEGRO_ALIGN_CENTRE, "NEXT: LEVEL %d", DC->level->current_level() + 1);
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(180, 180, 180),
				DC->window_width / 2., 365,
				ALLEGRO_ALIGN_CENTRE, "EVENTS / RECOVERY: NOT CONFIGURED");
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
				DC->window_width / 2., 440,
				ALLEGRO_ALIGN_CENTRE, "PRESS ENTER TO CONTINUE");
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(180, 180, 180),
				DC->window_width / 2., 475,
				ALLEGRO_ALIGN_CENTRE, "ESC TO EXIT");
			break;
		} case STATE::VIDEO: {
			al_clear_to_color(al_map_rgb(0, 0, 0));
			video_player->draw(
				0, 0,
				DC->window_width,
				DC->window_height);
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(230, 230, 230),
				DC->window_width - 15, DC->window_height - 30,
				ALLEGRO_ALIGN_RIGHT, "ENTER / ESC TO SKIP");
			break;
		} case STATE::PAUSE: {
			// game layout cover
			al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(50, 50, 50, 64));
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE], al_map_rgb(255, 255, 255),
				DC->window_width/2., DC->window_height/2.,
				ALLEGRO_ALIGN_CENTRE, "GAME PAUSED");
			break;
		} case STATE::END: {
			al_clear_to_color(al_map_rgb(15, 15, 15));
			const char *title = end_result == END_RESULT::WIN ? "YOU WIN" : "GAME OVER";
			ALLEGRO_COLOR title_color = end_result == END_RESULT::WIN
				? al_map_rgb(80, 220, 120)
				: al_map_rgb(240, 70, 70);
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE], title_color,
				DC->window_width / 2., DC->window_height / 2. - 40,
				ALLEGRO_ALIGN_CENTRE, title);
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
				DC->window_width / 2., DC->window_height / 2. + 20,
				ALLEGRO_ALIGN_CENTRE, "Press ESC to exit");
			break;
		}
	}
	// Scale the virtual canvas to the desktop without changing its resolution.
	al_set_target_backbuffer(display);
	al_clear_to_color(al_map_rgb(0, 0, 0));
	al_draw_scaled_bitmap(
		virtual_canvas,
		0, 0, DC->window_width, DC->window_height,
		viewport_x, viewport_y,
		DC->window_width * render_scale,
		DC->window_height * render_scale,
		0);
	al_flip_display();
}

bool
Game::play_video(const std::string &path) {
	if(state == STATE::VIDEO) return false;

	video_player = VideoCenter::get_instance()->play(
		path, al_get_default_mixer(), false);
	if(!video_player) {
		debug_log("<Game> failed to open video: %s\n", path.c_str());
		return false;
	}

	state_after_video = state;
	state = STATE::VIDEO;
	debug_log("<Game> state: change to VIDEO\n");
	return true;
}

void
Game::finish_video() {
	if(video_player) video_player->stop();
	video_player = nullptr;
	state = state_after_video;
	debug_log("<Game> VIDEO finished; return to previous state.\n");
}

void
Game::sync_level_background_video() {
	DataCenter *DC = DataCenter::get_instance();
	const bool should_play =
		(state == STATE::LEVEL || state == STATE::PAUSE) &&
		DC->level->current_level() == 1;

	if(should_play && !level_background_video) {
		level_background_video = VideoCenter::get_instance()->play(
			level1_background_video_path,
			al_get_default_mixer(),
			true);
		GAME_ASSERT(
			level_background_video != nullptr,
			"failed to play Level 1 background video.");
		if(state == STATE::PAUSE)
			level_background_video->set_paused(true);
	} else if(!should_play && level_background_video) {
		level_background_video->stop();
		level_background_video = nullptr;
	}
}

Game::~Game() {
	delete start_button;
	if(video_player) video_player->stop();
	if(level_background_video) level_background_video->stop();
	VideoCenter::get_instance()->clear();
	if(al_is_video_addon_initialized()) al_shutdown_video_addon();
	if(virtual_canvas) al_destroy_bitmap(virtual_canvas);
	if(display) al_destroy_display(display);
	if(timer) al_destroy_timer(timer);
	if(event_queue) al_destroy_event_queue(event_queue);
}
