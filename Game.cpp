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
#include "levels/LevelDesignerPage.h"
#include "ui/Button.h"
#include "ui/SharpTextRedirect.h"
#include "video/VideoPlayer.h"
#include "attacks/BulletSound.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_acodec.h>
#include <vector>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <random>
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
constexpr char settings_gear_img_path[] = "./assets/image/ui/settings-gear.png";
constexpr char level1_background_video_path[] = "./assets/video/level-background.ogv";
constexpr char background_sound_path[] = "./assets/sound/BackgroundMusic.ogg";
constexpr char start_music_path[] =
	"./assets/sound/menu/gymnopedie-no-1.ogg";
constexpr char flappy_left_img_path[] =
	"./assets/image/attacks/flappy-code-left.png";
constexpr char flappy_right_img_path[] =
	"./assets/image/attacks/flappy-code-right.png";
constexpr char spinning_cat_gif_path[] =
	"./assets/image/hazards/spinning-cat-transparent.gif";
constexpr char bus_img_path[] =
	"./assets/image/vehicles/bus-top-down.png";
constexpr char imposter_img_path[] =
	"./assets/image/hazards/imposter.png";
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
				DC->mouse.x = (event.mouse.x - viewport_x) / render_scale;
				DC->mouse.y = (event.mouse.y - viewport_y) / render_scale;
				DC->mouse_state[event.mouse.button] = true;
				DC->mouse_pressed[event.mouse.button] = true;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_UP: {
				DC->mouse.x = (event.mouse.x - viewport_x) / render_scale;
				DC->mouse.y = (event.mouse.y - viewport_y) / render_scale;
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
	level_designer_button = nullptr;
	settings_button = nullptr;
	resume_button = nullptr;
	volume_down_button = nullptr;
	volume_up_button = nullptr;
	exit_game_button = nullptr;
	buy_san_button = nullptr;
	buy_exam_button = nullptr;
	next_level_button = nullptr;
	restart_button = nullptr;
	level_designer_page = nullptr;
	settings_menu_open = false;
	video_player = nullptr;
	level_background_video = nullptr;
	start_music = nullptr;
	level_music = nullptr;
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
	VideoCenter *VC = VideoCenter::get_instance();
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
	BulletSound::preload();
	start_music = SC->play(start_music_path, ALLEGRO_PLAYMODE_LOOP);
	if(start_music) al_set_sample_instance_gain(start_music, 0.45f);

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
	ButtonColors designer_colors = start_button_colors;
	designer_colors.normal = al_map_rgb(35, 70, 105);
	designer_colors.hover = al_map_rgb(55, 120, 175);
	designer_colors.pressed = al_map_rgb(30, 55, 85);
	designer_colors.border = al_map_rgb(170, 220, 255);
	level_designer_button = new Button{
		Point{DC->window_width / 2.0, 460.0},
		270, 52,
		ButtonShape::RECTANGLE,
		"LEVEL DESIGNER",
		FC->courier_new[FontSize::MEDIUM],
		designer_colors};
	level_designer_page = new LevelDesignerPage{};

	ButtonColors settings_colors;
	settings_colors.normal = al_map_rgb(35, 35, 45);
	settings_colors.hover = al_map_rgb(70, 90, 130);
	settings_colors.pressed = al_map_rgb(45, 60, 95);
	settings_colors.border = al_map_rgb(220, 230, 255);
	settings_colors.text = al_map_rgb(255, 255, 255);
	ALLEGRO_BITMAP *settings_gear = IC->get(settings_gear_img_path);
	settings_button = new Button{
		Point{770.0, 30.0},
		44, 44,
		ButtonShape::CIRCLE,
		"",
		nullptr,
		settings_colors,
		settings_gear};
	settings_button->set_image_padding(7);

	ButtonColors menu_colors;
	menu_colors.normal = al_map_rgb(55, 60, 75);
	menu_colors.hover = al_map_rgb(85, 105, 150);
	menu_colors.pressed = al_map_rgb(50, 70, 110);
	menu_colors.border = al_map_rgb(230, 235, 255);
	menu_colors.text = al_map_rgb(255, 255, 255);
	volume_down_button = new Button{
		Point{315.0, 290.0}, 130, 50,
		ButtonShape::RECTANGLE, "VOLUME -",
		FC->courier_new[FontSize::SMALL], menu_colors};
	volume_up_button = new Button{
		Point{485.0, 290.0}, 130, 50,
		ButtonShape::RECTANGLE, "VOLUME +",
		FC->courier_new[FontSize::SMALL], menu_colors};
	resume_button = new Button{
		Point{400.0, 360.0}, 220, 55,
		ButtonShape::RECTANGLE, "RESUME",
		FC->courier_new[FontSize::MEDIUM], menu_colors};

	ButtonColors exit_colors = menu_colors;
	exit_colors.normal = al_map_rgb(115, 35, 40);
	exit_colors.hover = al_map_rgb(180, 50, 55);
	exit_colors.pressed = al_map_rgb(90, 25, 30);
	exit_game_button = new Button{
		Point{400.0, 500.0}, 220, 55,
		ButtonShape::RECTANGLE, "EXIT GAME",
		FC->courier_new[FontSize::MEDIUM], exit_colors};

	ButtonColors restart_colors = menu_colors;
	restart_colors.normal = al_map_rgb(45, 105, 70);
	restart_colors.hover = al_map_rgb(65, 160, 100);
	restart_colors.pressed = al_map_rgb(30, 80, 50);
	restart_colors.border = al_map_rgb(175, 255, 205);
	restart_button = new Button{
		Point{400.0, 430.0}, 220, 55,
		ButtonShape::RECTANGLE, "RESTART",
		FC->courier_new[FontSize::MEDIUM], restart_colors};

	ButtonColors recovery_colors;
	recovery_colors.normal = al_map_rgb(35, 105, 90);
	recovery_colors.hover = al_map_rgb(55, 155, 125);
	recovery_colors.pressed = al_map_rgb(25, 80, 70);
	recovery_colors.disabled = al_map_rgb(45, 55, 55);
	recovery_colors.border = al_map_rgb(160, 255, 220);
	recovery_colors.text = al_map_rgb(255, 255, 255);
	buy_san_button = new Button{
		Point{220.0, 365.0}, 300, 60,
		ButtonShape::RECTANGLE, "RESTORE 20 SAN  [1 TOKEN]",
		FC->courier_new[FontSize::SMALL], recovery_colors};

	ButtonColors exam_colors = recovery_colors;
	exam_colors.normal = al_map_rgb(110, 80, 25);
	exam_colors.hover = al_map_rgb(170, 125, 35);
	exam_colors.pressed = al_map_rgb(85, 60, 20);
	exam_colors.border = al_map_rgb(255, 225, 135);
	buy_exam_button = new Button{
		Point{580.0, 365.0}, 300, 60,
		ButtonShape::RECTANGLE, "BUY PAST EXAM  [2 TOKENS]",
		FC->courier_new[FontSize::SMALL], exam_colors};

	ButtonColors next_colors = menu_colors;
	next_colors.normal = al_map_rgb(50, 75, 125);
	next_colors.hover = al_map_rgb(75, 115, 190);
	next_colors.pressed = al_map_rgb(35, 55, 95);
	next_level_button = new Button{
		Point{400.0, 475.0}, 260, 58,
		ButtonShape::RECTANGLE, "NEXT LEVEL",
		FC->courier_new[FontSize::MEDIUM], next_colors};
	DC->level->init();
	DC->hero->init();

	// game start
	background = IC->get(background_img_path);
	start_background = IC->get(start_background_img_path);
	start_title_gif = GIFC->get(start_title_gif_path);
	// Preload the large gameplay assets once, outside level transitions.
	IC->get(flappy_left_img_path);
	IC->get(flappy_right_img_path);
	IC->get(bus_img_path);
	IC->get(imposter_img_path);
	GIFC->get(spinning_cat_gif_path);
	VC->get(level1_background_video_path);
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
	auto sync_input_state = [&]() {
		memcpy(DC->prev_key_state, DC->key_state, sizeof(DC->key_state));
		memcpy(DC->prev_mouse_state, DC->mouse_state, sizeof(DC->mouse_state));
		memset(DC->mouse_pressed, false, sizeof(DC->mouse_pressed));
	};
	const bool settings_clicked = settings_button->update();
	const bool pause_key_pressed =
		state == STATE::LEVEL &&
		DC->key_state[ALLEGRO_KEY_P] &&
		!DC->prev_key_state[ALLEGRO_KEY_P];

	if(settings_menu_open) {
		if(volume_down_button->update())
			SC->set_master_volume(SC->get_master_volume() - 0.1f);
		if(volume_up_button->update())
			SC->set_master_volume(SC->get_master_volume() + 0.1f);
		if(restart_button->update()) {
			restart_game();
			sync_input_state();
			return true;
		}
		if(exit_game_button->update())
			return false;

		const bool resume_clicked = resume_button->update();
		if(settings_clicked || resume_clicked || pause_key_pressed) {
			settings_menu_open = false;
			SC->set_paused(false);
			if(video_player) video_player->set_paused(false);
			if(level_background_video)
				level_background_video->set_paused(false);
		}
		sync_input_state();
		return true;
	}

	if(settings_clicked || pause_key_pressed) {
		settings_menu_open = true;
		SC->set_paused(true);
		if(video_player) video_player->set_paused(true);
		if(level_background_video)
			level_background_video->set_paused(true);
		sync_input_state();
		return true;
	}

	VC->update();

	switch(state) {
		case STATE::START: {
			static bool starting = false;
			static ALLEGRO_SAMPLE_INSTANCE *instance = nullptr;
			const bool enter_pressed =
				DC->key_state[ALLEGRO_KEY_ENTER] &&
				!DC->prev_key_state[ALLEGRO_KEY_ENTER];
			const bool start_clicked = start_button->update();
			const bool designer_clicked = level_designer_button->update();

			if(!starting && designer_clicked) {
				state = STATE::LEVEL_DESIGNER;
				debug_log("<Game> state: change to LEVEL_DESIGNER\n");
				break;
			}

			if(!starting && (enter_pressed || start_clicked)) {
				instance = SC->play(game_start_sound_path, ALLEGRO_PLAYMODE_ONCE);
				starting = true;
			}
			if(!starting && DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE])
				return false;

			if(starting && !SC->is_playing(instance)) {
				if(start_music) {
					al_stop_sample_instance(start_music);
					start_music = nullptr;
				}
				debug_log("<Game> state: change to PREPARATION before level 1\n");
				state = STATE::PREPARATION;
			}
			break;
		} case STATE::LEVEL_DESIGNER: {
			if(level_designer_page->update()) {
				state = STATE::START;
				debug_log("<Game> state: change to START\n");
			}
			break;
		} case STATE::LEVEL: {
			if(!level_music)
				level_music = SC->play(
					background_sound_path,
					ALLEGRO_PLAYMODE_LOOP);
			else if(!SC->is_playing(level_music))
				al_play_sample_instance(level_music);

			if(DC->player->is_insane()) {
				if(level_music && SC->is_playing(level_music))
					SC->toggle_playing(level_music);
				end_result = END_RESULT::SAN_LOSE;
				debug_log("<Game> state: change to END (SAN LOSE)\n");
				state = STATE::END;
				break;
			}
			if(DC->level->is_complete()) {
				if(level_music && SC->is_playing(level_music))
					SC->toggle_playing(level_music);
				DC->player->add_time_tokens(
					Player::level_clear_token_reward);
				debug_log(
					"<Game> level clear reward: +%d time tokens, total: %d.\n",
					Player::level_clear_token_reward,
					DC->player->get_time_tokens());
				if(DC->level->has_next_level()) {
					DC->level->enter_preparation();
					debug_log("<Game> state: change to PREPARATION\n");
					state = STATE::PREPARATION;
				} else {
					end_result = DC->player->HP >= Player::winning_score
						? END_RESULT::WIN
						: END_RESULT::NOT_ENOUGH_SCORE;
					debug_log(
						"<Game> state: change to END (%s), final score: %d.\n",
						end_result == END_RESULT::WIN ? "WIN" : "LOW SCORE",
						DC->player->HP);
					state = STATE::END;
				}
				break;
			}
			break;
		} case STATE::PREPARATION: {
			Player *player = DC->player;
			buy_san_button->set_enabled(
				player->can_purchase_san_recovery());
			buy_exam_button->set_enabled(
				player->can_purchase_past_exam());
			buy_san_button->set_text(
				player->SAN >= player->get_max_SAN()
					? "SAN FULL"
					: "RESTORE 20 SAN  [1 TOKEN]");
			buy_exam_button->set_text(
				player->get_past_exams() >= Player::max_past_exams
					? "PAST EXAMS FULL"
					: "BUY PAST EXAM  [2 TOKENS]");

			if(buy_san_button->update() &&
				player->purchase_san_recovery())
				debug_log(
					"<Preparation> restored SAN to %d; tokens: %d.\n",
					player->SAN,
					player->get_time_tokens());
			if(buy_exam_button->update() &&
				player->purchase_past_exam())
				debug_log(
					"<Preparation> bought past exam; exams: %d, tokens: %d.\n",
					player->get_past_exams(),
					player->get_time_tokens());

			const bool enter_pressed =
				DC->key_state[ALLEGRO_KEY_ENTER] &&
				!DC->prev_key_state[ALLEGRO_KEY_ENTER];
			const bool next_clicked = next_level_button->update();
			if(enter_pressed || next_clicked) {
				const bool before_first_level =
					DC->level->current_level() < 1;
				GAME_ASSERT(DC->level->next_level(), "failed to switch to next level.");
				DC->hero->init();
				if(!before_first_level && level_music &&
					!SC->is_playing(level_music))
					SC->toggle_playing(level_music);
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
		} case STATE::END: {
			if(restart_button->update()) {
				restart_game();
				break;
			}
			if(DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE])
				return false;
			break;
		}
	}
	sync_level_background_video();
	if(state == STATE::START || state == STATE::LEVEL_DESIGNER) {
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
	sync_input_state();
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
	SharpTextRenderer::begin_frame(
		render_scale,
		viewport_x,
		viewport_y,
		DC->window_width,
		DC->window_height);

	// Draw the game at its original 800x600 virtual resolution.
	al_set_target_bitmap(virtual_canvas);
	// Flush the screen first.
	al_clear_to_color(al_map_rgb(100, 100, 100));
	if(state != STATE::END) {
		// background
		if(level_background_video && state == STATE::LEVEL) {
			level_background_video->draw(
				0, 0,
				DC->game_field_width,
				DC->game_field_height);
		} else {
			al_draw_scaled_bitmap(
				background,
				0, 0,
				al_get_bitmap_width(background),
				al_get_bitmap_height(background),
				0, 0,
				DC->game_field_width,
				DC->game_field_height,
				0);
		}
		// user interface
		if(state == STATE::LEVEL) {
			DC->level->draw();
			ui->draw();
			OC->draw();
			DC->hero->draw();
			const int safety_seconds =
				DC->level->safety_seconds_remaining();
			if(safety_seconds > 0) {
				ALLEGRO_FONT *countdown_font =
					FC->cascadia_mono[FontSize::LARGE];
				al_draw_textf(
					countdown_font,
					al_map_rgba(0, 0, 0, 190),
					DC->game_field_width / 2.0 + 3.0,
					DC->game_field_height / 2.0 - 35.0 + 3.0,
					ALLEGRO_ALIGN_CENTRE,
					"%d",
					safety_seconds);
				al_draw_textf(
					countdown_font,
					al_map_rgb(120, 255, 210),
					DC->game_field_width / 2.0,
					DC->game_field_height / 2.0 - 35.0,
					ALLEGRO_ALIGN_CENTRE,
					"%d",
					safety_seconds);
			}
			draw_san_effects();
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
			level_designer_button->draw();
			break;
		} case STATE::LEVEL_DESIGNER: {
			level_designer_page->draw();
			break;
		} case STATE::LEVEL: {
			break;
		} case STATE::PREPARATION: {
			const bool before_first_level =
				DC->level->current_level() < 1;
			al_draw_filled_rectangle(
				0, 0, DC->window_width, DC->window_height,
				al_map_rgba(0, 0, 0, 180));
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE], al_map_rgb(255, 220, 100),
				DC->window_width / 2., 65,
				ALLEGRO_ALIGN_CENTRE, "PREPARATION");
			if(before_first_level) {
				al_draw_text(
					FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
					DC->window_width / 2., 130,
					ALLEGRO_ALIGN_CENTRE, "GET READY");
				al_draw_text(
					FC->courier_new[FontSize::MEDIUM], al_map_rgb(200, 220, 255),
					DC->window_width / 2., 165,
					ALLEGRO_ALIGN_CENTRE, "NEXT: LEVEL 1");
			} else {
				al_draw_textf(
					FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
					DC->window_width / 2., 130,
					ALLEGRO_ALIGN_CENTRE, "LEVEL %d CLEARED", DC->level->current_level());
				al_draw_textf(
					FC->courier_new[FontSize::MEDIUM], al_map_rgb(200, 220, 255),
					DC->window_width / 2., 165,
					ALLEGRO_ALIGN_CENTRE, "NEXT: LEVEL %d", DC->level->current_level() + 1);
			}
			al_draw_textf(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 225, 120),
				DC->window_width / 2., 215,
				ALLEGRO_ALIGN_CENTRE, "TIME TOKENS: %d",
				DC->player->get_time_tokens());
			al_draw_textf(
				FC->courier_new[FontSize::SMALL], al_map_rgb(255, 150, 150),
				135, 260,
				ALLEGRO_ALIGN_CENTRE, "SCORE: %d / %d",
				DC->player->HP, DC->player->get_max_HP());
			al_draw_textf(
				FC->courier_new[FontSize::SMALL], al_map_rgb(180, 230, 255),
				380, 260,
				ALLEGRO_ALIGN_CENTRE, "SAN: %d / %d",
				DC->player->SAN, DC->player->get_max_SAN());
			al_draw_textf(
				FC->courier_new[FontSize::SMALL], al_map_rgb(255, 225, 150),
				650, 260,
				ALLEGRO_ALIGN_CENTRE, "PAST EXAMS: %d / %d",
				DC->player->get_past_exams(), Player::max_past_exams);
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(205, 205, 215),
				DC->window_width / 2., 305,
				ALLEGRO_ALIGN_CENTRE,
				"PAST EXAM AUTO-BLOCKS THE NEXT HIT FOR 3 SECONDS");
			buy_san_button->draw();
			buy_exam_button->draw();
			next_level_button->draw();
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(180, 180, 180),
				DC->window_width / 2., 535,
				ALLEGRO_ALIGN_CENTRE, "ENTER: NEXT LEVEL    ESC: EXIT");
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
		} case STATE::END: {
			al_clear_to_color(al_map_rgb(15, 15, 15));
			const bool won = end_result == END_RESULT::WIN;
			const bool san_lost = end_result == END_RESULT::SAN_LOSE;
			const char *title = won
				? "YOU WIN"
				: san_lost ? "SAN COLLAPSE" : "NOT ENOUGH SCORE";
			const char *reason = won
				? "YOU SURVIVED ALL LEVELS WITH ENOUGH SCORE"
				: san_lost
					? "SAN REACHED 0"
					: "FINAL SCORE MUST BE AT LEAST 60";
			ALLEGRO_COLOR title_color = won
				? al_map_rgb(80, 220, 120)
				: san_lost
					? al_map_rgb(240, 70, 70)
					: al_map_rgb(255, 190, 70);
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE], title_color,
				DC->window_width / 2., 95,
				ALLEGRO_ALIGN_CENTRE, title);
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(210, 215, 225),
				DC->window_width / 2., 165,
				ALLEGRO_ALIGN_CENTRE, reason);
			al_draw_textf(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 150, 150),
				DC->window_width / 2., 230,
				ALLEGRO_ALIGN_CENTRE, "FINAL SCORE: %d / %d",
				DC->player->HP, DC->player->get_max_HP());
			al_draw_textf(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(170, 225, 255),
				DC->window_width / 2., 275,
				ALLEGRO_ALIGN_CENTRE, "FINAL SAN: %d / %d",
				DC->player->SAN, DC->player->get_max_SAN());
			al_draw_textf(
				FC->courier_new[FontSize::SMALL], al_map_rgb(255, 225, 140),
				DC->window_width / 2., 325,
				ALLEGRO_ALIGN_CENTRE,
				"TIME TOKENS: %d    PAST EXAMS: %d / %d",
				DC->player->get_time_tokens(),
				DC->player->get_past_exams(),
				Player::max_past_exams);
			restart_button->draw();
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(180, 180, 180),
				DC->window_width / 2., 500,
				ALLEGRO_ALIGN_CENTRE, "ESC: EXIT");
			break;
		}
	}
	if(settings_menu_open) {
		// The settings overlay replaces the underlying page text for this frame.
		SharpTextRenderer::clear();
		al_draw_filled_rectangle(
			0, 0, DC->window_width, DC->window_height,
			al_map_rgba(10, 10, 18, 185));
		al_draw_filled_rectangle(
			195, 105, 605, 545,
			al_map_rgba(25, 30, 45, 245));
		al_draw_rectangle(
			195, 105, 605, 545,
			al_map_rgb(220, 230, 255), 3);
		al_draw_text(
			FC->caviar_dreams[FontSize::LARGE], al_map_rgb(255, 225, 120),
			DC->window_width / 2., 135,
			ALLEGRO_ALIGN_CENTRE, "SETTINGS");
		al_draw_textf(
			FC->courier_new[FontSize::MEDIUM], al_map_rgb(255, 255, 255),
			DC->window_width / 2., 215,
			ALLEGRO_ALIGN_CENTRE, "VOLUME: %d%%",
			static_cast<int>(std::round(
				SoundCenter::get_instance()->get_master_volume() * 100.0f)));
		volume_down_button->draw();
		volume_up_button->draw();
		resume_button->draw();
		restart_button->draw();
		exit_game_button->draw();
	}
	settings_button->draw();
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
	SharpTextRenderer::flush();
	al_flip_display();
}

void
Game::draw_san_effects() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const int san = DC->player->SAN;
	if(san >= 75 || san <= 0) return;

	int noise_count = 10;
	int noise_alpha = 22;
	if(san < 50) {
		noise_count = 32;
		noise_alpha = 45;
	}
	if(san < 25) {
		noise_count = 72;
		noise_alpha = 78;
	}

	static std::mt19937 random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now()
			.time_since_epoch().count()));
	std::uniform_real_distribution<double> x_distribution(
		0.0,
		DC->game_field_width);
	std::uniform_real_distribution<double> y_distribution(
		0.0,
		DC->game_field_height);
	std::uniform_real_distribution<double> width_distribution(4.0, 90.0);
	std::uniform_real_distribution<double> height_distribution(1.0, 6.0);
	std::uniform_int_distribution<int> color_distribution(0, 1);

	for(int i = 0; i < noise_count; ++i) {
		const double x = x_distribution(random_engine);
		const double y = y_distribution(random_engine);
		const int color_choice = color_distribution(random_engine);
		ALLEGRO_COLOR color = color_choice == 0
			? al_map_rgba(80, 210, 255, noise_alpha)
			: al_map_rgba(255, 70, 110, noise_alpha);
		al_draw_filled_rectangle(
			x,
			y,
			x + width_distribution(random_engine),
			y + height_distribution(random_engine),
			color);
	}
	if(DC->player->controls_inverted()) {
		al_draw_text(
			FC->cascadia_mono[FontSize::SMALL],
			al_map_rgba(255, 80, 100, 220),
			DC->game_field_width / 2.0,
			DC->game_field_height - 35.0,
			ALLEGRO_ALIGN_CENTRE,
			"INPUT INVERTED");
	}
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
Game::restart_game() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();

	if(start_music) {
		al_stop_sample_instance(start_music);
		start_music = nullptr;
	}
	if(level_music) {
		al_stop_sample_instance(level_music);
		al_set_sample_instance_position(level_music, 0);
	}
	if(video_player) {
		video_player->stop();
		video_player = nullptr;
	}
	if(level_background_video) {
		level_background_video->stop();
		level_background_video = nullptr;
	}

	DC->level->enter_preparation();
	DC->level->init();
	DC->player->reset();
	DC->hero->init();
	end_result = END_RESULT::SAN_LOSE;
	state_after_video = STATE::PREPARATION;
	state = STATE::PREPARATION;
	settings_menu_open = false;
	SC->set_paused(false);
	debug_log("<Game> restarted; state: PREPARATION before level 1.\n");
}

void
Game::sync_level_background_video() {
	DataCenter *DC = DataCenter::get_instance();
	const bool is_level =
		state == STATE::LEVEL &&
		DC->level->current_level() >= 1;
	const bool is_level_preparation =
		state == STATE::PREPARATION &&
		DC->level->current_level() >= 1;

	if(is_level && !level_background_video) {
		level_background_video = VideoCenter::get_instance()->play(
			level1_background_video_path,
			al_get_default_mixer(),
			true);
		GAME_ASSERT(
			level_background_video != nullptr,
			"failed to play level background video.");
	} else if(is_level && level_background_video &&
		level_background_video->is_paused()) {
		level_background_video->set_paused(false);
	} else if(is_level_preparation && level_background_video &&
		!level_background_video->is_paused()) {
		level_background_video->set_paused(true);
	} else if(!is_level && !is_level_preparation && level_background_video) {
		level_background_video->stop();
		level_background_video = nullptr;
	}
}

Game::~Game() {
	if(start_music) al_stop_sample_instance(start_music);
	if(level_music) al_stop_sample_instance(level_music);
	delete start_button;
	delete level_designer_button;
	delete level_designer_page;
	delete settings_button;
	delete resume_button;
	delete volume_down_button;
	delete volume_up_button;
	delete exit_game_button;
	delete buy_san_button;
	delete buy_exam_button;
	delete next_level_button;
	delete restart_button;
	if(video_player) video_player->stop();
	if(level_background_video) level_background_video->stop();
	VideoCenter::get_instance()->clear();
	if(al_is_video_addon_initialized()) al_shutdown_video_addon();
	if(virtual_canvas) al_destroy_bitmap(virtual_canvas);
	if(display) al_destroy_display(display);
	if(timer) al_destroy_timer(timer);
	if(event_queue) al_destroy_event_queue(event_queue);
}
