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
#include "ui/NarrationScreen.h"
#include "ui/SharpTextRedirect.h"
#include "video/VideoPlayer.h"
#include "attacks/BulletSound.h"
#include "events/PreparationEvent.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_acodec.h>
#include <string>
#include <vector>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <random>
#include "main_character.h"

#ifdef _WIN32
#include <windows.h>
#endif

// fixed settings
constexpr char game_icon_img_path[] = "./assets/image/ui/code-heart.png";
constexpr char game_start_sound_path[] = "./assets/sound/growl.wav";
constexpr char background_img_path[] = "./assets/image/StartBackground.jpg";
constexpr char start_background_img_path[] = "./assets/image/NTHU-gate.jpg";
constexpr char start_title_gif_path[] = "./assets/image/handwriting-jump.gif";
constexpr char start_title_edition_img_path[] =
	"./assets/image/ui/title-edition-transparent.png";
constexpr char settings_gear_img_path[] = "./assets/image/ui/settings-gear.png";
constexpr char shop_app_icon_path[] = "./assets/image/ui/nthu-shop-icon.png";
constexpr char shop_header_img_path[] = "./assets/image/ui/eeclass-shop-header.png";
constexpr char dream_app_icon_path[] = "./assets/image/ui/dream-app-zzz.png";
constexpr char dream_app_label_path[] = "./assets/image/ui/dream-app-label.png";
constexpr char hero_normal_img_path[] = "./assets/image/Hero/normal.png";
constexpr char level1_background_video_path[] = "./assets/video/level-background.ogv";
constexpr char background_sound_path[] = "./assets/sound/BackgroundMusic.ogg";
constexpr char start_music_path[] =
	"./assets/sound/menu/gymnopedie-no-1.ogg";
constexpr double music_fade_in_seconds = 1.5;
constexpr double music_fade_out_seconds = 1.25;
constexpr float start_music_gain = 0.45f;
constexpr float level_music_gain = 1.0f;
constexpr int dream_event_token_cost = 1;
constexpr int dream_sanity_reward = 2;
const std::string buy_san_label =
	"BUY +" + std::to_string(Player::sanity_recovery_steps) +
	" SANITY [" + std::to_string(Player::san_recovery_cost) + "]";
const std::string buy_exam_label =
	"BUY EXAM [" + std::to_string(Player::past_exam_cost) + "]";
const std::string clear_game_label =
	"CLEAR GAME [" + std::to_string(Player::game_clear_cost) + "]";
const std::string clear_cost_label =
	"NEED " + std::to_string(Player::game_clear_cost) + " TOKENS";
constexpr double opening_narration_seconds = 5.0;
constexpr char opening_narration_text[] =
	u8"在經過一學期的程設後\n"
	u8"清算之日終於到來\n"
	u8"你的成績 將於此迎來裁定";
constexpr double dream_narration_seconds = 5.0;
constexpr char dream_narration_text[] =
	u8"你累了\n"
	u8"你決定去睡覺\n"
	u8"畢竟夢裡什麼都有";
constexpr double ending_narration_seconds = 6.5;
constexpr char win_narration_text[] =
	u8"你成功活過了期末\n"
	u8"你突然覺得很想吃麥當勞";
constexpr char sanity_lose_narration_text[] =
	u8"你是誰\n"
	u8"你在哪\n"
	u8"你不知道你為什麼在這裡\n"
	u8"你不知道你應該在哪裡";
constexpr char failing_grade_narration_text[] =
	u8"經過這一學期\n"
	u8"你認為計算機程式設計是一門有趣的課\n"
	u8"而好課\n"
	u8"當然值得一修再修";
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
constexpr int rule_book_page_count = 7;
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
	start_title_edition = nullptr;
	shop_header = nullptr;
	dream_app_label = nullptr;
	rule_hero_image = nullptr;
	rule_flappy_left_image = nullptr;
	rule_flappy_right_image = nullptr;
	rule_bus_image = nullptr;
	rule_imposter_image = nullptr;
	start_title_gif = nullptr;
	rule_cat_animation = nullptr;
	start_button = nullptr;
	load_game_button = nullptr;
	level_designer_button = nullptr;
	developer_mode_button = nullptr;
	developer_grade_button = nullptr;
	developer_sanity_button = nullptr;
	developer_tokens_button = nullptr;
	developer_grade_down_button = nullptr;
	developer_grade_up_button = nullptr;
	developer_sanity_down_button = nullptr;
	developer_sanity_up_button = nullptr;
	developer_skip_button = nullptr;
	developer_collapse_button = nullptr;
	developer_expand_button = nullptr;
	developer_close_button = nullptr;
	settings_button = nullptr;
	resume_button = nullptr;
	volume_down_button = nullptr;
	volume_up_button = nullptr;
	help_button = nullptr;
	help_back_button = nullptr;
	help_previous_button = nullptr;
	help_next_button = nullptr;
	menu_button = nullptr;
	exit_game_button = nullptr;
	shop_app_button = nullptr;
	event_app_button = nullptr;
	shop_back_button = nullptr;
	buy_san_button = nullptr;
	buy_exam_button = nullptr;
	buy_clear_button = nullptr;
	next_level_button = nullptr;
	save_game_button = nullptr;
	restart_button = nullptr;
	save_slot_back_button = nullptr;
	for(Button *&button : save_slot_buttons) button = nullptr;
	for(Button *&button : delete_slot_buttons) button = nullptr;
	level_designer_page = nullptr;
	settings_menu_open = false;
	settings_help_open = false;
	help_page = 0;
	dream_narration_shown = false;
	developer_mode_open = false;
	developer_panel_expanded = false;
	developer_lock_grade = false;
	developer_lock_sanity = false;
	developer_lock_tokens = false;
	shop_open = false;
	save_slot_write_mode = false;
	save_slot_return_state = STATE::START;
	video_player = nullptr;
	level_background_video = nullptr;
	start_music = nullptr;
	level_music = nullptr;
	state_after_video = STATE::START;
	music_state = STATE::START;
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
	const double scale_x = al_get_display_width(display) / static_cast<double>(DC->window_width);
	const double scale_y = al_get_display_height(display) / static_cast<double>(DC->window_height);
	render_scale = std::min(scale_x, scale_y);
	viewport_x = (al_get_display_width(display) - DC->window_width * render_scale) / 2.0;
	viewport_y = (al_get_display_height(display) - DC->window_height * render_scale) / 2.0;
	// Keep the 800x600 logical coordinate system, but render the scene at its
	// final on-screen resolution. This prevents photos and UI images from being
	// reduced to 800x600 and enlarged again when the frame is presented.
	const int canvas_width = std::max(
		1, static_cast<int>(std::lround(DC->window_width * render_scale)));
	const int canvas_height = std::max(
		1, static_cast<int>(std::lround(DC->window_height * render_scale)));
	GAME_ASSERT(
		virtual_canvas = al_create_bitmap(canvas_width, canvas_height),
		"failed to create high-resolution virtual canvas.");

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
	Player::preload_damage_sounds();
	SC->preload(background_sound_path);
	start_music = SC->play(start_music_path, ALLEGRO_PLAYMODE_LOOP);
	if(start_music)
		SC->fade_in(
			start_music, start_music_gain, music_fade_in_seconds);

	// init font setting
	FC->init();
	narration_screen = std::make_unique<NarrationScreen>();
	narration_screen->set_font(FC->chinese[FontSize::LARGE]);

	ui = new UI();
	ui->init();
	ButtonColors start_button_colors;
	start_button_colors.normal = al_map_rgb(18, 33, 48);
	start_button_colors.hover = al_map_rgb(20, 85, 105);
	start_button_colors.pressed = al_map_rgb(12, 55, 72);
	start_button_colors.border = al_map_rgb(90, 220, 235);
	start_button_colors.text = al_map_rgb(255, 255, 255);
	start_button = new Button{
		Point{250.0, 335.0},
		420, 54,
		ButtonShape::SLANTED,
		"NEW GAME",
		FC->caviar_dreams[FontSize::MEDIUM],
		start_button_colors};
	start_button->set_border_thickness(3);
	ButtonColors load_colors = start_button_colors;
	load_colors.normal = al_map_rgb(18, 33, 48);
	load_colors.hover = al_map_rgb(20, 85, 105);
	load_colors.pressed = al_map_rgb(12, 55, 72);
	load_colors.border = al_map_rgb(90, 220, 235);
	load_game_button = new Button{
		Point{250.0, 400.0},
		420, 54,
		ButtonShape::SLANTED,
		"LOAD GAME",
		FC->caviar_dreams[FontSize::MEDIUM],
		load_colors};
	load_game_button->set_border_thickness(3);
	ButtonColors designer_colors = start_button_colors;
	designer_colors.normal = al_map_rgb(18, 33, 48);
	designer_colors.hover = al_map_rgb(20, 85, 105);
	designer_colors.pressed = al_map_rgb(12, 55, 72);
	designer_colors.border = al_map_rgb(90, 220, 235);
	level_designer_button = new Button{
		Point{250.0, 465.0},
		420, 54,
		ButtonShape::SLANTED,
		"LEVEL DESIGNER",
		FC->caviar_dreams[FontSize::MEDIUM],
		designer_colors};
	level_designer_button->set_border_thickness(3);

	ButtonColors developer_start_colors = start_button_colors;
	developer_start_colors.normal = al_map_rgb(48, 22, 38);
	developer_start_colors.hover = al_map_rgb(125, 42, 72);
	developer_start_colors.pressed = al_map_rgb(85, 28, 52);
	developer_start_colors.border = al_map_rgb(255, 105, 145);
	developer_mode_button = new Button{
		Point{250.0, 530.0},
		420, 54,
		ButtonShape::SLANTED,
		"DEVELOPER MODE",
		FC->caviar_dreams[FontSize::MEDIUM],
		developer_start_colors};
	developer_mode_button->set_border_thickness(3);

	ButtonColors developer_panel_colors;
	developer_panel_colors.normal = al_map_rgb(32, 38, 55);
	developer_panel_colors.hover = al_map_rgb(68, 82, 118);
	developer_panel_colors.pressed = al_map_rgb(45, 55, 85);
	developer_panel_colors.disabled = al_map_rgb(28, 30, 38);
	developer_panel_colors.border = al_map_rgb(145, 165, 205);
	developer_panel_colors.text = al_map_rgb(245, 248, 255);
	developer_grade_button = new Button{
		Point{630.0, 160.0}, 280, 36,
		ButtonShape::RECTANGLE, "LOCK GRADE: OFF",
		FC->cascadia_mono[FontSize::SMALL], developer_panel_colors};
	developer_sanity_button = new Button{
		Point{630.0, 201.0}, 280, 36,
		ButtonShape::RECTANGLE, "LOCK SAN: OFF",
		FC->cascadia_mono[FontSize::SMALL], developer_panel_colors};
	developer_tokens_button = new Button{
		Point{630.0, 242.0}, 280, 36,
		ButtonShape::RECTANGLE, "LOCK TOKENS: OFF",
		FC->cascadia_mono[FontSize::SMALL], developer_panel_colors};
	developer_grade_down_button = new Button{
		Point{510.0, 290.0}, 60, 36,
		ButtonShape::RECTANGLE, "-",
		FC->cascadia_mono[FontSize::MEDIUM], developer_panel_colors};
	developer_grade_up_button = new Button{
		Point{750.0, 290.0}, 60, 36,
		ButtonShape::RECTANGLE, "+",
		FC->cascadia_mono[FontSize::MEDIUM], developer_panel_colors};
	developer_sanity_down_button = new Button{
		Point{510.0, 334.0}, 60, 36,
		ButtonShape::RECTANGLE, "-",
		FC->cascadia_mono[FontSize::MEDIUM], developer_panel_colors};
	developer_sanity_up_button = new Button{
		Point{750.0, 334.0}, 60, 36,
		ButtonShape::RECTANGLE, "+",
		FC->cascadia_mono[FontSize::MEDIUM], developer_panel_colors};
	developer_skip_button = new Button{
		Point{630.0, 380.0}, 280, 36,
		ButtonShape::RECTANGLE, "SKIP CURRENT SECTION",
		FC->cascadia_mono[FontSize::SMALL], developer_panel_colors};
	developer_collapse_button = new Button{
		Point{557.5, 426.0}, 135, 36,
		ButtonShape::RECTANGLE, "COLLAPSE",
		FC->cascadia_mono[FontSize::SMALL], developer_panel_colors};
	developer_expand_button = new Button{
		Point{730.0, 125.0}, 110, 40,
		ButtonShape::SLANTED, "DEV PANEL",
		FC->cascadia_mono[FontSize::SMALL], developer_panel_colors};
	ButtonColors developer_close_colors = developer_panel_colors;
	developer_close_colors.normal = al_map_rgb(105, 32, 48);
	developer_close_colors.hover = al_map_rgb(165, 45, 65);
	developer_close_colors.pressed = al_map_rgb(75, 22, 35);
	developer_close_colors.border = al_map_rgb(255, 135, 150);
	developer_close_button = new Button{
		Point{702.5, 426.0}, 135, 36,
		ButtonShape::RECTANGLE, "DISABLE",
		FC->cascadia_mono[FontSize::SMALL], developer_close_colors};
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
		Point{315.0, 215.0}, 130, 46,
		ButtonShape::RECTANGLE, "VOLUME -",
		FC->courier_new[FontSize::SMALL], menu_colors};
	volume_up_button = new Button{
		Point{485.0, 215.0}, 130, 46,
		ButtonShape::RECTANGLE, "VOLUME +",
		FC->courier_new[FontSize::SMALL], menu_colors};
	resume_button = new Button{
		Point{400.0, 280.0}, 220, 44,
		ButtonShape::RECTANGLE, "RESUME",
		FC->courier_new[FontSize::MEDIUM], menu_colors};
	help_button = new Button{
		Point{400.0, 335.0}, 220, 44,
		ButtonShape::RECTANGLE, "HELP",
		FC->courier_new[FontSize::MEDIUM], menu_colors};
	help_back_button = new Button{
		Point{400.0, 525.0}, 160, 46,
		ButtonShape::RECTANGLE, "< BACK",
		FC->courier_new[FontSize::SMALL], menu_colors};
	help_previous_button = new Button{
		Point{185.0, 525.0}, 150, 46,
		ButtonShape::RECTANGLE, "< PREV",
		FC->courier_new[FontSize::SMALL], menu_colors};
	help_next_button = new Button{
		Point{615.0, 525.0}, 150, 46,
		ButtonShape::RECTANGLE, "NEXT >",
		FC->courier_new[FontSize::SMALL], menu_colors};
	menu_button = new Button{
		Point{400.0, 390.0}, 220, 44,
		ButtonShape::RECTANGLE, "MENU",
		FC->courier_new[FontSize::MEDIUM], menu_colors};

	ButtonColors exit_colors = menu_colors;
	exit_colors.normal = al_map_rgb(115, 35, 40);
	exit_colors.hover = al_map_rgb(180, 50, 55);
	exit_colors.pressed = al_map_rgb(90, 25, 30);
	exit_game_button = new Button{
		Point{400.0, 500.0}, 220, 44,
		ButtonShape::RECTANGLE, "EXIT GAME",
		FC->courier_new[FontSize::MEDIUM], exit_colors};

	ButtonColors restart_colors = menu_colors;
	restart_colors.normal = al_map_rgb(45, 105, 70);
	restart_colors.hover = al_map_rgb(65, 160, 100);
	restart_colors.pressed = al_map_rgb(30, 80, 50);
	restart_colors.border = al_map_rgb(175, 255, 205);
	restart_button = new Button{
		Point{400.0, 445.0}, 220, 44,
		ButtonShape::RECTANGLE, "RESTART",
		FC->courier_new[FontSize::MEDIUM], restart_colors};

	ButtonColors shop_app_colors;
	shop_app_colors.normal = al_map_rgb(245, 245, 250);
	shop_app_colors.hover = al_map_rgb(220, 230, 255);
	shop_app_colors.pressed = al_map_rgb(190, 205, 240);
	shop_app_colors.border = al_map_rgb(220, 225, 245);
	ALLEGRO_BITMAP *shop_app_icon = IC->get(shop_app_icon_path);
	shop_app_button = new Button{
		Point{330.0, 365.0}, 92, 92,
		ButtonShape::RECTANGLE, "", nullptr,
		shop_app_colors, shop_app_icon};
	shop_app_button->set_border_thickness(3);
	shop_app_button->set_image_padding(10);

	ButtonColors event_app_colors;
	event_app_colors.normal = al_map_rgb(28, 42, 65);
	event_app_colors.hover = al_map_rgb(48, 78, 118);
	event_app_colors.pressed = al_map_rgb(20, 31, 50);
	event_app_colors.border = al_map_rgb(130, 220, 255);
	event_app_colors.text = al_map_rgb(220, 245, 255);
	ALLEGRO_BITMAP *dream_app_icon = IC->get(dream_app_icon_path);
	event_app_button = new Button{
		Point{470.0, 365.0}, 92, 92,
		ButtonShape::RECTANGLE, "", nullptr,
		event_app_colors, dream_app_icon};
	event_app_button->set_border_thickness(3);
	event_app_button->set_image_padding(8);
	preparation_event = std::make_unique<PreparationEvent>();

	ButtonColors shop_back_colors;
	shop_back_colors.normal = al_map_rgb(45, 55, 75);
	shop_back_colors.hover = al_map_rgb(75, 95, 135);
	shop_back_colors.pressed = al_map_rgb(35, 45, 65);
	shop_back_colors.border = al_map_rgb(220, 230, 255);
	shop_back_button = new Button{
		Point{85.0, 42.0}, 120, 44,
		ButtonShape::RECTANGLE, "< BACK",
		FC->courier_new[FontSize::SMALL], shop_back_colors};

	ButtonColors recovery_colors;
	recovery_colors.normal = al_map_rgb(35, 105, 90);
	recovery_colors.hover = al_map_rgb(55, 155, 125);
	recovery_colors.pressed = al_map_rgb(25, 80, 70);
	recovery_colors.disabled = al_map_rgb(45, 55, 55);
	recovery_colors.border = al_map_rgb(160, 255, 220);
	recovery_colors.text = al_map_rgb(255, 255, 255);
	buy_san_button = new Button{
		Point{165.0, 430.0}, 205, 58,
		ButtonShape::RECTANGLE, buy_san_label,
		FC->courier_new[FontSize::SMALL], recovery_colors};

	ButtonColors exam_colors = recovery_colors;
	exam_colors.normal = al_map_rgb(110, 80, 25);
	exam_colors.hover = al_map_rgb(170, 125, 35);
	exam_colors.pressed = al_map_rgb(85, 60, 20);
	exam_colors.border = al_map_rgb(255, 225, 135);
	buy_exam_button = new Button{
		Point{400.0, 430.0}, 205, 58,
		ButtonShape::RECTANGLE, buy_exam_label,
		FC->courier_new[FontSize::SMALL], exam_colors};

	ButtonColors clear_colors = exit_colors;
	clear_colors.border = al_map_rgb(255, 170, 170);
	buy_clear_button = new Button{
		Point{635.0, 430.0}, 205, 58,
		ButtonShape::RECTANGLE, clear_game_label,
		FC->courier_new[FontSize::SMALL], clear_colors};

	ButtonColors next_colors = menu_colors;
	next_colors.normal = al_map_rgb(50, 75, 125);
	next_colors.hover = al_map_rgb(75, 115, 190);
	next_colors.pressed = al_map_rgb(35, 55, 95);
	next_level_button = new Button{
		Point{535.0, 475.0}, 230, 58,
		ButtonShape::RECTANGLE, "NEXT LEVEL",
		FC->courier_new[FontSize::MEDIUM], next_colors};
	ButtonColors save_colors = menu_colors;
	save_colors.normal = al_map_rgb(45, 105, 70);
	save_colors.hover = al_map_rgb(65, 160, 100);
	save_colors.pressed = al_map_rgb(30, 80, 50);
	save_colors.border = al_map_rgb(175, 255, 205);
	save_game_button = new Button{
		Point{265.0, 475.0}, 230, 58,
		ButtonShape::RECTANGLE, "SAVE GAME",
		FC->courier_new[FontSize::MEDIUM], save_colors};

	ButtonColors slot_colors;
	slot_colors.normal = al_map_rgb(35, 43, 62);
	slot_colors.hover = al_map_rgb(52, 68, 98);
	slot_colors.pressed = al_map_rgb(28, 35, 52);
	slot_colors.disabled = al_map_rgb(28, 31, 40);
	slot_colors.border = al_map_rgb(135, 165, 220);
	slot_colors.text = al_map_rgb(255, 255, 255);
	ButtonColors delete_colors = exit_colors;
	delete_colors.disabled = al_map_rgb(48, 48, 55);
	for(int i = 0; i < SaveGameManager::slot_count; ++i) {
		const double y = 195.0 + i * 125.0;
		save_slot_buttons[i] = new Button{
			Point{350.0, y}, 560, 90,
			ButtonShape::RECTANGLE, "", nullptr, slot_colors};
		delete_slot_buttons[i] = new Button{
			Point{690.0, y}, 110, 42,
			ButtonShape::RECTANGLE, "DELETE",
			FC->courier_new[FontSize::SMALL], delete_colors};
	}
	save_slot_back_button = new Button{
		Point{95.0, 545.0}, 140, 46,
		ButtonShape::RECTANGLE, "< BACK",
		FC->courier_new[FontSize::SMALL], menu_colors};
	refresh_save_slots();
	DC->level->init();
	DC->hero->init();

	// game start
	background = IC->get(background_img_path);
	start_background = IC->get(start_background_img_path);
	start_title_edition = IC->get(start_title_edition_img_path);
	shop_header = IC->get(shop_header_img_path);
	dream_app_label = IC->get(dream_app_label_path);
	start_title_gif = GIFC->get(start_title_gif_path);
	// Preload the large gameplay assets once, outside level transitions.
	// The rule book borrows these same resources for its illustrations.
	rule_hero_image = IC->get(hero_normal_img_path);
	rule_flappy_left_image = IC->get(flappy_left_img_path);
	rule_flappy_right_image = IC->get(flappy_right_img_path);
	rule_bus_image = IC->get(bus_img_path);
	rule_imposter_image = IC->get(imposter_img_path);
	rule_cat_animation = GIFC->get(spinning_cat_gif_path);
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
	// Settings and HELP are modal. Do not let their clicks reach the developer
	// panel or the START screen underneath them.
	if(!settings_menu_open)
		update_developer_mode();
	const bool settings_clicked = settings_button->update();
	const bool pause_key_pressed =
		state == STATE::LEVEL &&
		DC->key_state[ALLEGRO_KEY_P] &&
		!DC->prev_key_state[ALLEGRO_KEY_P];

	if(settings_menu_open) {
		if(settings_help_open) {
			help_previous_button->set_enabled(help_page > 0);
			help_next_button->set_enabled(
				help_page + 1 < rule_book_page_count);
			if(help_previous_button->update()) --help_page;
			if(help_next_button->update()) ++help_page;
			if(help_back_button->update())
				settings_help_open = false;
			if(settings_clicked || pause_key_pressed) {
				settings_help_open = false;
				settings_menu_open = false;
				SC->set_paused(false);
				if(video_player) video_player->set_paused(false);
				if(level_background_video)
					level_background_video->set_paused(false);
			}
			sync_input_state();
			return true;
		}
		if(volume_down_button->update())
			SC->set_master_volume(SC->get_master_volume() - 0.1f);
		if(volume_up_button->update())
			SC->set_master_volume(SC->get_master_volume() + 0.1f);
		if(help_button->update()) {
			help_page = 0;
			settings_help_open = true;
			sync_input_state();
			return true;
		}
		if(menu_button->update()) {
			return_to_start_menu();
			sync_input_state();
			return true;
		}
		if(restart_button->update()) {
			restart_game();
			sync_input_state();
			return true;
		}
		if(exit_game_button->update())
			return false;

		const bool resume_clicked = resume_button->update();
		if(settings_clicked || resume_clicked || pause_key_pressed) {
			settings_help_open = false;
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
		settings_help_open = false;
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
			const bool load_clicked = load_game_button->update();
			const bool designer_clicked = level_designer_button->update();

			if(!starting && load_clicked) {
				open_save_slots(false, STATE::START);
				break;
			}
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
				narration_screen->start(
					opening_narration_text,
					opening_narration_seconds);
				starting = false;
				debug_log("<Game> state: change to NARRATION\n");
				state = STATE::NARRATION;
			}
			break;
		} case STATE::NARRATION: {
			const bool space_pressed =
				DC->key_state[ALLEGRO_KEY_SPACE] &&
				!DC->prev_key_state[ALLEGRO_KEY_SPACE];
			if(space_pressed) narration_screen->advance_line();
			narration_screen->update();
			if(narration_screen->is_finished()) {
				debug_log(
					"<Game> NARRATION finished; change to PREPARATION before level 1\n");
				state = STATE::PREPARATION;
			}
			break;
		} case STATE::DREAM_NARRATION: {
			const bool space_pressed =
				DC->key_state[ALLEGRO_KEY_SPACE] &&
				!DC->prev_key_state[ALLEGRO_KEY_SPACE];
			if(space_pressed) narration_screen->advance_line();
			narration_screen->update();
			if(narration_screen->is_finished()) {
				DC->hero->init();
				preparation_event->start_random();
				state = STATE::PREPARATION_EVENT;
				debug_log(
					"<Game> dream narration finished; random dream event started.\n");
			}
			break;
		} case STATE::END_NARRATION: {
			const bool space_pressed =
				DC->key_state[ALLEGRO_KEY_SPACE] &&
				!DC->prev_key_state[ALLEGRO_KEY_SPACE];
			if(space_pressed) narration_screen->advance_line();
			narration_screen->update();
			if(narration_screen->is_finished()) {
				state = STATE::END;
				debug_log(
					"<Game> ending narration finished; state: END.\n");
			}
			break;
		} case STATE::SAVE_SLOTS: {
			const bool escape_pressed =
				DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE];
			if(save_slot_back_button->update() || escape_pressed) {
				state = save_slot_return_state;
				break;
			}

			for(int i = 0; i < SaveGameManager::slot_count; ++i) {
				delete_slot_buttons[i]->set_enabled(save_slot_data[i].valid);
				save_slot_buttons[i]->set_enabled(
					save_slot_write_mode || save_slot_data[i].valid);
				if(delete_slot_buttons[i]->update()) {
					if(SaveGameManager::erase(i)) refresh_save_slots();
					break;
				}
				if(!save_slot_buttons[i]->update()) continue;
				if(save_slot_write_mode)
					save_game_to_slot(i);
				else
					load_game_from_slot(i);
				break;
			}
			break;
		} case STATE::LEVEL_DESIGNER: {
			const bool return_to_start = level_designer_page->update();
			CustomLevelDefinition definition;
			if(level_designer_page->consume_play_request(definition)) {
				DC->player->reset();
				DC->player->set_past_exams(definition.initial_past_exams);
				DC->hero->init();
				GAME_ASSERT(
					DC->level->start_designer_level(definition),
					"failed to start designer level.");
				if(start_music) {
					SC->fade_out(
						start_music, music_fade_out_seconds, true);
					start_music = nullptr;
				}
				shop_open = false;
				debug_log(
					"<Game> state: change from LEVEL_DESIGNER directly to LEVEL.\n");
				state = STATE::LEVEL;
			} else if(return_to_start) {
				state = STATE::START;
				debug_log("<Game> state: change to START\n");
			}
			break;
		} case STATE::LEVEL: {
			if(!level_music) {
				level_music = SC->play(
					background_sound_path,
					ALLEGRO_PLAYMODE_LOOP);
				SC->fade_in(
					level_music, level_music_gain, music_fade_in_seconds);
			} else if(!SC->is_playing(level_music)) {
				al_play_sample_instance(level_music);
				SC->fade_in(
					level_music, level_music_gain, music_fade_in_seconds);
			}

			if(DC->player->is_insane()) {
				if(level_music) {
					SC->fade_out(
						level_music, music_fade_out_seconds, true);
					level_music = nullptr;
				}
				debug_log(
					"<Game> state: change to ending narration (SANITY LOSE)\n");
				begin_ending(END_RESULT::SANITY_LOSE);
				break;
			}
			if(DC->level->is_complete()) {
				if(DC->player->has_failing_grade()) {
					if(level_music) {
						SC->fade_out(
							level_music, music_fade_out_seconds, true);
						level_music = nullptr;
					}
					debug_log(
						"<Game> state: change to ending narration (FAILING GRADE) after level %d.\n",
						DC->level->current_level());
					begin_ending(END_RESULT::FAILING_GRADE);
					break;
				}
				if(DC->level->is_designer_level()) {
					if(level_music) {
						SC->fade_out(
							level_music, music_fade_out_seconds, true);
						level_music = nullptr;
					}
					debug_log(
						"<Game> single designer level completed.\n");
					begin_ending(END_RESULT::WIN);
					break;
				}
				DC->player->add_time_tokens(
					Player::level_clear_token_reward);
				debug_log(
					"<Game> level clear reward: +%d time tokens, total: %d.\n",
					Player::level_clear_token_reward,
					DC->player->get_time_tokens());
				if(DC->level->has_next_level()) {
					if(level_music)
						SC->fade_to(
							level_music, 0.0f,
							music_fade_out_seconds, false);
					DC->level->enter_preparation();
					debug_log("<Game> state: change to PREPARATION\n");
					state = STATE::PREPARATION;
				} else {
					if(level_music) {
						SC->fade_out(
							level_music, music_fade_out_seconds, true);
						level_music = nullptr;
					}
					debug_log(
						"<Game> state: change to ending narration (WIN), final grade: %s.\n",
						DC->player->get_grade_label());
					begin_ending(END_RESULT::WIN);
				}
				break;
			}
			break;
		} case STATE::PREPARATION: {
			Player *player = DC->player;
			const bool escape_pressed =
				DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE];
			buy_san_button->set_enabled(
				player->can_purchase_san_recovery());
			buy_exam_button->set_enabled(
				player->can_purchase_past_exam());
			buy_clear_button->set_enabled(
				player->can_purchase_game_clear());
			event_app_button->set_enabled(
			player->get_time_tokens() >= dream_event_token_cost);
			buy_san_button->set_text(
				player->get_sanity_index() >=
					player->get_max_sanity_index()
					? "SANITY FULL"
					: buy_san_label);
			buy_exam_button->set_text(
				player->get_past_exams() >= Player::max_past_exams
					? "PAST EXAMS FULL"
					: buy_exam_label);
			buy_clear_button->set_text(
				player->can_purchase_game_clear()
					? clear_game_label
					: clear_cost_label);

			if(shop_open) {
				if(shop_back_button->update() || escape_pressed) {
					shop_open = false;
					break;
				}

				if(buy_san_button->update() &&
					player->purchase_san_recovery())
					debug_log(
						"<Shop> restored sanity to %s (%s); tokens: %d.\n",
						player->get_sanity_emoji(),
						player->get_sanity_name(),
						player->get_time_tokens());
				if(buy_exam_button->update() &&
					player->purchase_past_exam())
					debug_log(
						"<Shop> bought past exam; exams: %d, tokens: %d.\n",
						player->get_past_exams(),
						player->get_time_tokens());
				if(buy_clear_button->update() &&
					player->purchase_game_clear()) {
					shop_open = false;
					if(level_music) {
						SC->fade_out(
							level_music, music_fade_out_seconds, true);
						level_music = nullptr;
					}
					if(player->is_insane())
						end_result = END_RESULT::SANITY_LOSE;
					else if(player->has_failing_grade())
						end_result = END_RESULT::FAILING_GRADE;
					else
						end_result = END_RESULT::WIN;
					debug_log(
						"<Shop> game clear purchased; result: %s, grade: %s, sanity: %s (%s), tokens: %d.\n",
						end_result == END_RESULT::WIN
							? "WIN"
							: end_result == END_RESULT::SANITY_LOSE
								? "SANITY LOSE"
								: "FAILING GRADE",
						player->get_grade_label(),
						player->get_sanity_emoji(),
						player->get_sanity_name(),
						player->get_time_tokens());
					begin_ending(end_result);
				}
				break;
			}

			if(shop_app_button->update()) {
				shop_open = true;
				break;
			}
			if(event_app_button->update()) {
				player->spend_time_tokens(dream_event_token_cost);
				if(!dream_narration_shown) {
					dream_narration_shown = true;
					narration_screen->start(
						dream_narration_text,
						dream_narration_seconds);
					state = STATE::DREAM_NARRATION;
					debug_log(
						"<Game> first dream narration started; tokens: %d.\n",
						player->get_time_tokens());
				} else {
					DC->hero->init();
					preparation_event->start_random();
					state = STATE::PREPARATION_EVENT;
					debug_log(
						"<Game> subsequent dream started without narration; tokens: %d.\n",
						player->get_time_tokens());
				}
				break;
			}
			if(save_game_button->update()) {
				open_save_slots(true, STATE::PREPARATION);
				break;
			}

			const bool enter_pressed =
				DC->key_state[ALLEGRO_KEY_ENTER] &&
				!DC->prev_key_state[ALLEGRO_KEY_ENTER];
			const bool next_clicked = next_level_button->update();
			if(enter_pressed || next_clicked) {
				shop_open = false;
				const bool before_first_level =
					DC->level->current_level() < 1;
				GAME_ASSERT(DC->level->next_level(), "failed to switch to next level.");
				DC->hero->init();
				if(!before_first_level && level_music) {
					if(!SC->is_playing(level_music))
						al_play_sample_instance(level_music);
					SC->fade_to(
						level_music, level_music_gain,
						music_fade_in_seconds, false);
				}
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			}
			if(escape_pressed)
				return false;
			break;
		} case STATE::PREPARATION_EVENT: {
			const bool escape_pressed =
				DC->key_state[ALLEGRO_KEY_ESCAPE] &&
				!DC->prev_key_state[ALLEGRO_KEY_ESCAPE];
			if(escape_pressed) {
				preparation_event->stop();
				state = STATE::PREPARATION;
				debug_log("<Game> preparation event cancelled.\n");
				break;
			}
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
	sync_music_for_state();
	SC->update();
	if(state == STATE::LEVEL) {
		DC->player->update();
		ui->update();
		DC->hero->update();
		DC->level->update();
		OC->update();
	} else if(state == STATE::PREPARATION_EVENT) {
		ui->update();
		if(preparation_event->allows_hero_movement())
			DC->hero->update();
		preparation_event->update();
		if(preparation_event->has_failed()) {
			preparation_event->stop();
			state = STATE::PREPARATION;
			debug_log(
				"<Dream event> failed; returned to PREPARATION.\n");
		} else if(preparation_event->is_finished()) {
			DC->player->restore_sanity(dream_sanity_reward);
			preparation_event->stop();
			state = STATE::PREPARATION;
			debug_log(
				"<Dream event> cleared without damage; sanity: %s (%s).\n",
				DC->player->get_sanity_emoji(),
				DC->player->get_sanity_name());
		}
	}
	// Dream events can return to PREPARATION after the regular state switch.
	// Sync once more so the fallback music starts without a silent frame.
	sync_music_for_state();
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

	// Draw with logical 800x600 coordinates into a high-resolution canvas.
	al_set_target_bitmap(virtual_canvas);
	ALLEGRO_TRANSFORM canvas_transform;
	al_identity_transform(&canvas_transform);
	al_scale_transform(&canvas_transform, render_scale, render_scale);
	al_use_transform(&canvas_transform);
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
				constexpr double title_width = 430;
				constexpr double title_height = 216;
				constexpr double title_x = 25;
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
			if(start_title_edition) {
				constexpr double edition_width = 300;
				constexpr double edition_center_x = 400;
				constexpr double edition_center_y = 185;
				constexpr double edition_bob_amplitude = 4;
				constexpr double edition_bob_speed = 2.2;
				constexpr double edition_angle =
					-3.14159265358979323846 / 6.0;
				const double source_width =
					al_get_bitmap_width(start_title_edition);
				const double source_height =
					al_get_bitmap_height(start_title_edition);
				const double edition_scale =
					edition_width / source_width;
				const double bob_offset =
					std::sin(al_get_time() * edition_bob_speed) *
					edition_bob_amplitude;
				al_draw_scaled_rotated_bitmap(
					start_title_edition,
					source_width / 2.0, source_height / 2.0,
					edition_center_x,
					edition_center_y + bob_offset,
					edition_scale, edition_scale,
					edition_angle,
					0);
			}
			start_button->draw();
			load_game_button->draw();
			level_designer_button->draw();
			developer_mode_button->draw();
			break;
		} case STATE::NARRATION:
		case STATE::DREAM_NARRATION:
		case STATE::END_NARRATION: {
			narration_screen->draw();
			break;
		} case STATE::SAVE_SLOTS: {
			al_draw_filled_rectangle(
				0, 0, DC->window_width, DC->window_height,
				al_map_rgba(8, 12, 22, 225));
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE],
				al_map_rgb(255, 225, 130),
				DC->window_width / 2.0, 42,
				ALLEGRO_ALIGN_CENTRE,
				save_slot_write_mode ? "SAVE GAME" : "LOAD GAME");
			al_draw_text(
				FC->courier_new[FontSize::SMALL],
				al_map_rgb(185, 195, 220),
				DC->window_width / 2.0, 105,
				ALLEGRO_ALIGN_CENTRE,
				save_slot_write_mode
					? "CHOOSE A SLOT - EXISTING DATA WILL BE OVERWRITTEN"
					: "CHOOSE ONE OF THREE SAVE SLOTS");

			static constexpr const char *grade_labels[] = {
				"F", "C-", "C", "C+", "B-",
				"B", "B+", "A-", "A", "A+"};
			static constexpr const char *sanity_names[] = {
				"DIZZY", "OVERWHELMED", "SAD", "NUMB", "CALM", "JOYFUL"};
			for(int i = 0; i < SaveGameManager::slot_count; ++i) {
				const double y = 195.0 + i * 125.0;
				save_slot_buttons[i]->draw();
				al_draw_textf(
					FC->caviar_dreams[FontSize::MEDIUM],
					al_map_rgb(255, 225, 130),
					95, y - 28,
					ALLEGRO_ALIGN_LEFT, "SLOT %d", i + 1);
				if(save_slot_data[i].valid) {
					const SaveGameData &data = save_slot_data[i];
					al_draw_textf(
						FC->courier_new[FontSize::SMALL],
						al_map_rgb(225, 230, 245),
						95, y + 5,
						ALLEGRO_ALIGN_LEFT,
						"NEXT LEVEL %d   GRADE %s   SANITY %s",
						data.completed_level + 1,
						grade_labels[data.grade_index],
						sanity_names[data.sanity_index]);
					al_draw_textf(
						FC->courier_new[FontSize::SMALL],
						al_map_rgb(160, 210, 195),
						600, y + 5,
						ALLEGRO_ALIGN_RIGHT,
						"TOKENS %d   EXAMS %d",
						data.time_tokens, data.past_exams);
					delete_slot_buttons[i]->draw();
				} else {
					al_draw_text(
						FC->courier_new[FontSize::MEDIUM],
						al_map_rgb(125, 135, 155),
						350, y - 9,
						ALLEGRO_ALIGN_CENTRE,
						"EMPTY SLOT");
				}
			}
			save_slot_back_button->draw();
			break;
		} case STATE::LEVEL_DESIGNER: {
			level_designer_page->draw();
			break;
		} case STATE::LEVEL: {
			break;
		} case STATE::PREPARATION_EVENT: {
			preparation_event->draw();
			DC->hero->draw_without_damage_flash();
			ui->draw();
			break;
		} case STATE::PREPARATION: {
			if(shop_open) {
				al_draw_filled_rectangle(
					0, 0, DC->window_width, DC->window_height,
					al_map_rgb(20, 24, 35));
				al_draw_filled_rectangle(
					30, 60, 770, 570,
					al_map_rgb(245, 247, 252));
				al_draw_rectangle(
					30, 60, 770, 570,
					al_map_rgb(185, 195, 220), 3);
				if(shop_header) {
					al_draw_scaled_bitmap(
						shop_header,
						0, 0,
						al_get_bitmap_width(shop_header),
						al_get_bitmap_height(shop_header),
						40, 70, 720, 129, 0);
				}
				al_draw_textf(
					FC->courier_new[FontSize::SMALL], al_map_rgb(85, 65, 135),
					745, 205, ALLEGRO_ALIGN_RIGHT,
					"TIME TOKENS: %d", DC->player->get_time_tokens());
				shop_back_button->draw();

				al_draw_filled_rounded_rectangle(
					50, 225, 280, 525, 14, 14,
					al_map_rgb(226, 246, 240));
				al_draw_rounded_rectangle(
					50, 225, 280, 525, 14, 14,
					al_map_rgb(70, 150, 125), 3);
				al_draw_text(
					FC->caviar_dreams[FontSize::MEDIUM], al_map_rgb(30, 105, 85),
					165, 255, ALLEGRO_ALIGN_CENTRE, "SANITY RECOVERY");
				al_draw_textf(
					FC->courier_new[FontSize::LARGE], al_map_rgb(45, 145, 115),
					165, 305, ALLEGRO_ALIGN_CENTRE, "+%d SANITY",
					Player::sanity_recovery_steps);
				al_draw_text(
					FC->courier_new[FontSize::SMALL], al_map_rgb(55, 70, 75),
					130, 365, ALLEGRO_ALIGN_CENTRE, "CURRENT");
				al_draw_text(
					FC->emoji[FontSize::MEDIUM], al_map_rgb(55, 70, 75),
					210, 356, ALLEGRO_ALIGN_CENTRE,
					DC->player->get_sanity_emoji());

				al_draw_filled_rounded_rectangle(
					285, 225, 515, 525, 14, 14,
					al_map_rgb(255, 244, 215));
				al_draw_rounded_rectangle(
					285, 225, 515, 525, 14, 14,
					al_map_rgb(175, 125, 35), 3);
				al_draw_text(
					FC->caviar_dreams[FontSize::MEDIUM], al_map_rgb(130, 85, 20),
					400, 255, ALLEGRO_ALIGN_CENTRE, "PAST EXAM");
				al_draw_text(
					FC->courier_new[FontSize::MEDIUM], al_map_rgb(165, 110, 25),
					400, 310, ALLEGRO_ALIGN_CENTRE, "3 SEC SHIELD");
				al_draw_textf(
					FC->courier_new[FontSize::SMALL], al_map_rgb(70, 65, 50),
					400, 365, ALLEGRO_ALIGN_CENTRE,
					"OWNED: %d / %d", DC->player->get_past_exams(),
					Player::max_past_exams);

				al_draw_filled_rounded_rectangle(
					520, 225, 750, 525, 14, 14,
					al_map_rgb(255, 226, 226));
				al_draw_rounded_rectangle(
					520, 225, 750, 525, 14, 14,
					al_map_rgb(175, 65, 70), 3);
				al_draw_text(
					FC->caviar_dreams[FontSize::MEDIUM], al_map_rgb(135, 40, 45),
					635, 255, ALLEGRO_ALIGN_CENTRE, "CLEAR GAME");
				al_draw_text(
					FC->courier_new[FontSize::MEDIUM], al_map_rgb(180, 60, 65),
					635, 310, ALLEGRO_ALIGN_CENTRE, "SKIP TO END");
				al_draw_text(
					FC->courier_new[FontSize::SMALL], al_map_rgb(80, 55, 60),
					635, 355, ALLEGRO_ALIGN_CENTRE, "CHECKS SANITY + GRADE");

				buy_san_button->draw();
				buy_exam_button->draw();
				buy_clear_button->draw();
				break;
			}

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
				ALLEGRO_ALIGN_CENTRE, "GRADE: %s",
				DC->player->get_grade_label());
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(180, 230, 255),
				350, 260,
				ALLEGRO_ALIGN_CENTRE, "SANITY");
			al_draw_text(
				FC->emoji[FontSize::MEDIUM], al_map_rgb(180, 230, 255),
				430, 250,
				ALLEGRO_ALIGN_CENTRE, DC->player->get_sanity_emoji());
			al_draw_textf(
				FC->courier_new[FontSize::SMALL], al_map_rgb(255, 225, 150),
				650, 260,
				ALLEGRO_ALIGN_CENTRE, "PAST EXAMS: %d / %d",
				DC->player->get_past_exams(), Player::max_past_exams);
			shop_app_button->draw();
			event_app_button->draw();
			al_draw_text(
				FC->courier_new[FontSize::SMALL], al_map_rgb(225, 225, 240),
				330, 420,
				ALLEGRO_ALIGN_CENTRE, "eeclass");
			if(dream_app_label) {
				al_draw_scaled_bitmap(
					dream_app_label,
					0, 0,
					al_get_bitmap_width(dream_app_label),
					al_get_bitmap_height(dream_app_label),
					395, 407, 150, 30, 0);
			}
			save_game_button->draw();
			next_level_button->draw();
			break;
		} case STATE::VIDEO: {
			al_clear_to_color(al_map_rgb(0, 0, 0));
			video_player->draw(
				0, 0,
				DC->window_width,
				DC->window_height);
			break;
		} case STATE::END: {
			al_clear_to_color(al_map_rgb(15, 15, 15));
			const bool won = end_result == END_RESULT::WIN;
			const bool san_lost = end_result == END_RESULT::SANITY_LOSE;
			const char *title = won
				? "YOU WIN"
				: san_lost ? "SANITY COLLAPSE" : "FAILING GRADE";
			const char *reason = won
				? "YOU SURVIVED WITH A PASSING GRADE"
				: san_lost
					? "SANITY REACHED THE LOWEST STATE"
					: "GRADE REACHED F AT LEVEL END";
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
				ALLEGRO_ALIGN_CENTRE, "FINAL GRADE: %s",
				DC->player->get_grade_label());
			al_draw_text(
				FC->courier_new[FontSize::MEDIUM], al_map_rgb(170, 225, 255),
				350, 275,
				ALLEGRO_ALIGN_CENTRE, "FINAL SANITY");
			al_draw_text(
				FC->emoji[FontSize::LARGE], al_map_rgb(170, 225, 255),
				515, 265,
				ALLEGRO_ALIGN_CENTRE, DC->player->get_sanity_emoji());
			al_draw_textf(
				FC->courier_new[FontSize::SMALL], al_map_rgb(255, 225, 140),
				DC->window_width / 2., 325,
				ALLEGRO_ALIGN_CENTRE,
				"TIME TOKENS: %d    PAST EXAMS: %d / %d",
				DC->player->get_time_tokens(),
				DC->player->get_past_exams(),
				Player::max_past_exams);
			restart_button->draw();
			break;
		}
	}
	if(settings_menu_open) {
		// The settings overlay replaces the underlying page text for this frame.
		SharpTextRenderer::clear();
		al_draw_filled_rectangle(
			0, 0, DC->window_width, DC->window_height,
			al_map_rgba(10, 10, 18, 185));
		if(settings_help_open) {
			draw_rule_book();
		} else {
			al_draw_filled_rectangle(
				195, 65, 605, 570,
				al_map_rgba(25, 30, 45, 245));
			al_draw_rectangle(
				195, 65, 605, 570,
				al_map_rgb(220, 230, 255), 3);
			al_draw_text(
				FC->caviar_dreams[FontSize::LARGE],
				al_map_rgb(255, 225, 120),
				DC->window_width / 2., 90,
				ALLEGRO_ALIGN_CENTRE, "SETTINGS");
			al_draw_textf(
				FC->courier_new[FontSize::MEDIUM],
				al_map_rgb(255, 255, 255),
				DC->window_width / 2., 165,
				ALLEGRO_ALIGN_CENTRE, "VOLUME: %d%%",
				static_cast<int>(std::round(
					SoundCenter::get_instance()->get_master_volume() * 100.0f)));
			volume_down_button->draw();
			volume_up_button->draw();
			resume_button->draw();
			help_button->draw();
			menu_button->draw();
			restart_button->draw();
			exit_game_button->draw();
		}
	}
	settings_button->draw();
	if(!settings_menu_open)
		draw_developer_mode();
	// Present the already high-resolution canvas without another resize pass.
	al_set_target_backbuffer(display);
	ALLEGRO_TRANSFORM identity_transform;
	al_identity_transform(&identity_transform);
	al_use_transform(&identity_transform);
	al_clear_to_color(al_map_rgb(0, 0, 0));
	al_draw_bitmap(virtual_canvas, viewport_x, viewport_y, 0);
	SharpTextRenderer::flush();
	al_flip_display();
}

void
Game::update_developer_mode() {
	DataCenter *DC = DataCenter::get_instance();
	Player *player = DC->player;
	const bool was_open = developer_mode_open;
	const bool was_expanded = developer_panel_expanded;
	if(state == STATE::START && developer_mode_button->update()) {
		developer_mode_open = true;
		developer_panel_expanded = true;
		debug_log("<Developer> mode opened from START.\n");
	}

	if(developer_mode_open) {
		if(developer_panel_expanded) {
			const bool can_skip =
				state == STATE::NARRATION ||
				state == STATE::DREAM_NARRATION ||
				state == STATE::END_NARRATION ||
				state == STATE::LEVEL ||
				state == STATE::PREPARATION ||
				state == STATE::PREPARATION_EVENT ||
				state == STATE::VIDEO ||
				state == STATE::END;
			developer_skip_button->set_enabled(can_skip);

			if(developer_grade_button->update())
				developer_lock_grade = !developer_lock_grade;
			if(developer_sanity_button->update())
				developer_lock_sanity = !developer_lock_sanity;
			if(developer_tokens_button->update())
				developer_lock_tokens = !developer_lock_tokens;

			developer_grade_down_button->set_enabled(
				player && !developer_lock_grade &&
				player->get_grade_index() > 0);
			developer_grade_up_button->set_enabled(
				player && !developer_lock_grade &&
				player->get_grade_index() < player->get_max_grade_index());
			developer_sanity_down_button->set_enabled(
				player && !developer_lock_sanity &&
				player->get_sanity_index() > 0);
			developer_sanity_up_button->set_enabled(
				player && !developer_lock_sanity &&
				player->get_sanity_index() < player->get_max_sanity_index());
			if(player && developer_grade_down_button->update())
				player->adjust_grade(-1);
			if(player && developer_grade_up_button->update())
				player->adjust_grade(1);
			if(player && developer_sanity_down_button->update())
				player->adjust_sanity(-1);
			if(player && developer_sanity_up_button->update())
				player->adjust_sanity(1);
			if(developer_skip_button->update())
				skip_current_section();
			if(developer_collapse_button->update())
				developer_panel_expanded = false;
			if(developer_close_button->update()) {
				developer_mode_open = false;
				developer_panel_expanded = false;
				developer_lock_grade = false;
				developer_lock_sanity = false;
				developer_lock_tokens = false;
				debug_log("<Developer> mode closed.\n");
			}
		} else if(developer_expand_button->update()) {
			developer_panel_expanded = true;
		}
	}

	developer_grade_button->set_text(
		developer_lock_grade
			? "LOCK GRADE: ON"
			: "LOCK GRADE: OFF");
	developer_sanity_button->set_text(
		developer_lock_sanity
			? "LOCK SAN: ON"
			: "LOCK SAN: OFF");
	developer_tokens_button->set_text(
		developer_lock_tokens
			? "LOCK TOKENS: ON"
			: "LOCK TOKENS: OFF");

	if(player) {
		player->set_grade_locked(
			developer_mode_open && developer_lock_grade);
		player->set_sanity_locked(
			developer_mode_open && developer_lock_sanity);
		player->set_tokens_locked(
			developer_mode_open && developer_lock_tokens);
	}

	// Consume clicks inside the panel after its buttons have handled them, but
	// keep the rest of the START page usable so NEW GAME can still be clicked.
	const bool opened_this_frame = !was_open && developer_mode_open;
	const bool pointer_inside_panel =
		(was_expanded || developer_panel_expanded)
		? (DC->mouse.x >= 475.0 && DC->mouse.x <= 785.0 &&
			DC->mouse.y >= 105.0 && DC->mouse.y <= 452.0)
		: (DC->mouse.x >= 675.0 && DC->mouse.x <= 785.0 &&
			DC->mouse.y >= 105.0 && DC->mouse.y <= 145.0);
	if(opened_this_frame || ((was_open || developer_mode_open) &&
		pointer_inside_panel))
		DC->mouse_pressed[1] = false;
}

void
Game::skip_current_section() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	switch(state) {
		case STATE::NARRATION:
			narration_screen->stop();
			state = STATE::PREPARATION;
			debug_log("<Developer> skipped the opening narration.\n");
			break;
		case STATE::DREAM_NARRATION:
			narration_screen->stop();
			DC->hero->init();
			preparation_event->start_random();
			state = STATE::PREPARATION_EVENT;
			debug_log("<Developer> skipped the dream narration.\n");
			break;
		case STATE::END_NARRATION:
			narration_screen->stop();
			state = STATE::END;
			debug_log("<Developer> skipped the ending narration.\n");
			break;
		case STATE::LEVEL:
			DC->level->skip_current_section();
			debug_log("<Developer> skipped the current level section.\n");
			break;
		case STATE::PREPARATION:
			if(DC->level->next_level()) {
				DC->hero->init();
				if(level_music) {
					if(!SC->is_playing(level_music))
						al_play_sample_instance(level_music);
					SC->fade_to(
						level_music, level_music_gain,
						music_fade_in_seconds, false);
				}
				state = STATE::LEVEL;
				debug_log("<Developer> skipped PREPARATION.\n");
			}
			break;
		case STATE::PREPARATION_EVENT:
			preparation_event->stop();
			state = STATE::PREPARATION;
			debug_log("<Developer> skipped the dream event.\n");
			break;
		case STATE::VIDEO:
			finish_video();
			debug_log("<Developer> skipped the video section.\n");
			break;
		case STATE::SAVE_SLOTS:
			state = save_slot_return_state;
			break;
		case STATE::LEVEL_DESIGNER:
			state = STATE::START;
			break;
		case STATE::END:
			restart_game();
			break;
		case STATE::START:
			break;
	}
}

void
Game::draw_developer_mode() {
	if(!developer_mode_open) return;
	if(!developer_panel_expanded) {
		developer_expand_button->draw();
		return;
	}
	FontCenter *FC = FontCenter::get_instance();
	constexpr double left = 475.0;
	constexpr double top = 105.0;
	constexpr double right = 785.0;
	constexpr double bottom = 452.0;
	al_draw_filled_rectangle(
		left, top, right, bottom,
		al_map_rgba(5, 10, 18, 235));
	al_draw_rectangle(
		left, top, right, bottom,
		al_map_rgb(255, 105, 90), 2.0f);
	al_draw_text(
		FC->cascadia_mono[FontSize::MEDIUM],
		al_map_rgb(255, 125, 100),
		(left + right) / 2.0, top + 12.0,
		ALLEGRO_ALIGN_CENTRE, "DEVELOPER MODE");
	developer_grade_button->draw();
	developer_sanity_button->draw();
	developer_tokens_button->draw();
	Player *player = DataCenter::get_instance()->player;
	if(player) {
		al_draw_textf(
			FC->cascadia_mono[FontSize::SMALL],
			al_map_rgb(225, 235, 255),
			(left + right) / 2.0, 282.0,
			ALLEGRO_ALIGN_CENTRE,
			"GRADE / HP: %s", player->get_grade_label());
		al_draw_textf(
			FC->cascadia_mono[FontSize::SMALL],
			al_map_rgb(225, 235, 255),
			(left + right) / 2.0, 326.0,
			ALLEGRO_ALIGN_CENTRE,
			"SAN: %s", player->get_sanity_name());
	}
	developer_grade_down_button->draw();
	developer_grade_up_button->draw();
	developer_sanity_down_button->draw();
	developer_sanity_up_button->draw();
	developer_skip_button->draw();
	developer_collapse_button->draw();
	developer_close_button->draw();
}

void
Game::draw_san_effects() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	if(DC->player->controls_inverted()) {
		al_draw_text(
			FC->cascadia_mono[FontSize::SMALL],
			al_map_rgba(255, 80, 100, 220),
			DC->game_field_width / 2.0,
			DC->game_field_height - 35.0,
			ALLEGRO_ALIGN_CENTRE,
			"INPUT INVERTED - 3 SECOND EFFECT");
	}
	if(!DC->player->sanity_noise_active()) return;

	const int sanity = DC->player->get_sanity_index();
	const int noise_count = sanity <= 1 ? 72 : 42;
	const int noise_alpha = sanity <= 1 ? 78 : 52;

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
	al_draw_text(
		FC->cascadia_mono[FontSize::SMALL],
		al_map_rgba(255, 100, 125, 225),
		DC->game_field_width / 2.0,
		DC->game_field_height - 35.0,
		ALLEGRO_ALIGN_CENTRE,
		"VISUAL NOISE - 3 SECOND EFFECT");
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
Game::begin_ending(END_RESULT result) {
	end_result = result;
	const char *subtitle = win_narration_text;
	if(result == END_RESULT::SANITY_LOSE)
		subtitle = sanity_lose_narration_text;
	else if(result == END_RESULT::FAILING_GRADE)
		subtitle = failing_grade_narration_text;
	narration_screen->start(subtitle, ending_narration_seconds);
	state = STATE::END_NARRATION;
}

void
Game::restart_game() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	shop_open = false;
	if(preparation_event) preparation_event->stop();
	if(narration_screen) narration_screen->stop();

	if(level_music) {
		SC->fade_out(level_music, music_fade_out_seconds, true);
		level_music = nullptr;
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
	end_result = END_RESULT::SANITY_LOSE;
	state_after_video = STATE::PREPARATION;
	state = STATE::PREPARATION;
	settings_menu_open = false;
	settings_help_open = false;
	dream_narration_shown = false;
	SC->set_paused(false);
	debug_log("<Game> restarted; state: PREPARATION before level 1.\n");
}

void
Game::return_to_start_menu() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	shop_open = false;
	if(preparation_event) preparation_event->stop();
	if(narration_screen) narration_screen->stop();
	if(level_music) {
		SC->fade_out(level_music, music_fade_out_seconds, true);
		level_music = nullptr;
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
	end_result = END_RESULT::SANITY_LOSE;
	dream_narration_shown = false;
	developer_mode_open = false;
	developer_panel_expanded = false;
	developer_lock_grade = false;
	developer_lock_sanity = false;
	developer_lock_tokens = false;
	settings_help_open = false;
	settings_menu_open = false;
	state_after_video = STATE::START;
	state = STATE::START;
	SC->set_paused(false);
	if(!start_music)
		start_music = SC->play(start_music_path, ALLEGRO_PLAYMODE_LOOP);
	else if(!SC->is_playing(start_music))
		al_play_sample_instance(start_music);
	SC->fade_to(
		start_music, start_music_gain, music_fade_in_seconds, false);
	debug_log("<Game> returned to START menu and reset the current run.\n");
}

void
Game::refresh_save_slots() {
	for(int i = 0; i < SaveGameManager::slot_count; ++i)
		save_slot_data[i] = SaveGameManager::load(i);
}

void
Game::open_save_slots(bool write_mode, STATE return_state) {
	save_slot_write_mode = write_mode;
	save_slot_return_state = return_state;
	refresh_save_slots();
	state = STATE::SAVE_SLOTS;
	debug_log(
		"<Save> opened %s menu.\n",
		write_mode ? "save" : "load");
}

void
Game::save_game_to_slot(int slot_index) {
	DataCenter *DC = DataCenter::get_instance();
	SaveGameData data;
	data.valid = true;
	data.completed_level = DC->level->current_level();
	data.grade_index = DC->player->get_grade_index();
	data.sanity_index = DC->player->get_sanity_index();
	data.time_tokens = DC->player->get_time_tokens();
	data.past_exams = DC->player->get_past_exams();
	if(SaveGameManager::save(slot_index, data)) {
		refresh_save_slots();
		debug_log(
			"<Save> saved slot %d after level %d.\n",
			slot_index + 1,
			data.completed_level);
	} else {
		debug_log("<Save> failed to save slot %d.\n", slot_index + 1);
	}
}

void
Game::load_game_from_slot(int slot_index) {
	if(slot_index < 0 || slot_index >= SaveGameManager::slot_count ||
		!save_slot_data[slot_index].valid)
		return;

	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	const SaveGameData data = save_slot_data[slot_index];
	if(level_music) {
		SC->fade_out(level_music, music_fade_out_seconds, true);
		level_music = nullptr;
	}
	DC->level->restore_preparation(data.completed_level);
	DC->player->restore_progress(
		data.grade_index,
		data.sanity_index,
		data.time_tokens,
		data.past_exams);
	DC->hero->init();
	shop_open = false;
	settings_menu_open = false;
	settings_help_open = false;
	dream_narration_shown = false;
	state_after_video = STATE::PREPARATION;
	state = STATE::PREPARATION;
	debug_log(
		"<Save> loaded slot %d; next level %d, grade %s, sanity %s.\n",
		slot_index + 1,
		data.completed_level + 1,
		DC->player->get_grade_label(),
		DC->player->get_sanity_name());
}

void
Game::sync_music_for_state() {
	const bool state_changed = state != music_state;
	if(state_changed) music_state = state;

	// LEVEL and dream events have dedicated tracks. Every other screen,
	// including VIDEO, uses the calm START music as a guaranteed fallback.
	const bool use_level_music = state == STATE::LEVEL;
	const bool use_start_music =
		!use_level_music && state != STATE::PREPARATION_EVENT;
	SoundCenter *SC = SoundCenter::get_instance();

	// Create or resume the level track during the state transition itself.
	// This avoids a silent frame before the LEVEL update branch runs.
	if(use_level_music) {
		if(!level_music) {
			level_music = SC->play(
				background_sound_path, ALLEGRO_PLAYMODE_LOOP);
			if(level_music)
				SC->fade_in(
					level_music, level_music_gain,
					music_fade_in_seconds);
		} else if(!SC->is_playing(level_music)) {
			al_play_sample_instance(level_music);
			SC->fade_in(
				level_music, level_music_gain,
				music_fade_in_seconds);
		} else if(state_changed) {
			SC->fade_to(
				level_music, level_music_gain,
				music_fade_in_seconds, false);
		}
	} else if(level_music && state_changed) {
		// Preserve the instance for the next level, but keep every non-level
		// screen free of overlapping level music.
		SC->fade_to(
			level_music, 0.0f,
			music_fade_out_seconds, false);
	}

	if(use_start_music) {
		if(!start_music) {
			start_music = SC->play(
				start_music_path, ALLEGRO_PLAYMODE_LOOP);
			if(start_music)
				SC->fade_in(
					start_music, start_music_gain,
					music_fade_in_seconds);
		} else if(!SC->is_playing(start_music)) {
			al_play_sample_instance(start_music);
			SC->fade_in(
				start_music, start_music_gain,
				music_fade_in_seconds);
		} else if(state_changed) {
			SC->fade_to(
				start_music, start_music_gain,
				music_fade_in_seconds, false);
		}
	} else if(start_music && state_changed) {
		SC->fade_out(start_music, music_fade_out_seconds, true);
		start_music = nullptr;
	}
}

void
Game::sync_level_background_video() {
	DataCenter *DC = DataCenter::get_instance();
	const bool is_level =
		state == STATE::LEVEL &&
		DC->level->current_level() >= 1;
	const bool is_level_preparation =
		(state == STATE::PREPARATION ||
			state == STATE::DREAM_NARRATION ||
			state == STATE::PREPARATION_EVENT) &&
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

void
Game::draw_rule_book() {
	FontCenter *FC = FontCenter::get_instance();
	const ALLEGRO_COLOR title_color = al_map_rgb(255, 225, 120);
	const ALLEGRO_COLOR heading_color = al_map_rgb(120, 225, 255);
	const ALLEGRO_COLOR text_color = al_map_rgb(225, 232, 245);
	const ALLEGRO_COLOR muted_color = al_map_rgb(165, 180, 205);
	const ALLEGRO_COLOR accent_color = al_map_rgb(115, 235, 180);

	auto text = [&](const char *value, float x, float y,
		ALLEGRO_COLOR color = al_map_rgb(225, 232, 245),
		ALLEGRO_FONT *font = nullptr, int align = ALLEGRO_ALIGN_LEFT) {
		ALLEGRO_FONT *rule_font = font
			? font : FC->chinese_bold[FontSize::SMALL];
		// Only the rule book uses bold Chinese. English fonts and the rest of
		// the game keep their original appearance.
		for(const int size : FontSize::list) {
			if(rule_font == FC->chinese[size]) {
				rule_font = FC->chinese_bold[size];
				break;
			}
		}
		SharpTextRenderer::draw_text(
			rule_font,
			color, x, y, align, value);
	};
	auto image_fit = [&](ALLEGRO_BITMAP *bitmap, float center_x,
		float center_y, float max_width, float max_height) {
		if(!bitmap) return;
		const float width = static_cast<float>(al_get_bitmap_width(bitmap));
		const float height = static_cast<float>(al_get_bitmap_height(bitmap));
		if(width <= 0 || height <= 0) return;
		const float scale = std::min(max_width / width, max_height / height);
		const float draw_width = width * scale;
		const float draw_height = height * scale;
		al_draw_scaled_bitmap(
			bitmap, 0, 0, width, height,
			center_x - draw_width / 2.0f,
			center_y - draw_height / 2.0f,
			draw_width, draw_height, 0);
	};
	auto card = [&](float x1, float y1, float x2, float y2,
		ALLEGRO_COLOR border = al_map_rgb(70, 120, 160)) {
		al_draw_filled_rounded_rectangle(
			x1, y1, x2, y2, 8, 8, al_map_rgba(30, 38, 57, 235));
		al_draw_rounded_rectangle(x1, y1, x2, y2, 8, 8, border, 2);
	};

	al_draw_filled_rectangle(45, 35, 755, 565, al_map_rgba(20, 25, 40, 248));
	al_draw_rectangle(45, 35, 755, 565, al_map_rgb(135, 205, 255), 3);
	text(u8"遊戲規則書", 400, 45, title_color,
		FC->chinese[FontSize::LARGE], ALLEGRO_ALIGN_CENTRE);
	char page_text[16];
	std::snprintf(page_text, sizeof(page_text), "%d / %d",
		help_page + 1, rule_book_page_count);
	al_draw_text(FC->courier_new[FontSize::SMALL], muted_color,
		725, 58, ALLEGRO_ALIGN_RIGHT, page_text);
	al_draw_line(70, 91, 730, 91, al_map_rgb(70, 115, 150), 2);

	switch(help_page) {
		case 0: {
			text(u8"一、目標與遊戲流程", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			image_fit(rule_hero_image, 150, 228, 105, 105);
			text(u8"你將操作愛心，撐過一連串程式設計彈幕。",
				225, 137, text_color);
			text(u8"理智耗盡會立即失敗。關卡結束時成績為 F 也會失敗。",
				225, 171, text_color);
			text(u8"若尚未在商店選擇通關，遊戲會繼續產生新關卡。",
				225, 205, text_color);
			al_draw_textf(FC->chinese_bold[FontSize::SMALL], accent_color,
				225, 239, ALLEGRO_ALIGN_LEFT,
				u8"花 %d Token 購買通關後，依當下成績與理智判定結局。",
				Player::game_clear_cost);

			const char *steps[] = {
				u8"開始", u8"準備", u8"三秒倒數", u8"戰鬥", u8"返回準備"
			};
			for(int i = 0; i < 5; ++i) {
				const float x = 120.0f + i * 140.0f;
				card(x - 52, 330, x + 52, 382,
					i == 3 ? al_map_rgb(255, 115, 125) : al_map_rgb(95, 195, 235));
				text(steps[i], x, 344, text_color,
					FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
				if(i < 4) {
					al_draw_line(x + 56, 356, x + 80, 356,
						al_map_rgb(190, 210, 235), 3);
					al_draw_filled_triangle(x + 80, 350, x + 80, 362,
						x + 90, 356, al_map_rgb(190, 210, 235));
				}
			}
			text(u8"準備頁可以使用商店、存檔、進入夢境或前往下一關。",
				400, 420, muted_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			break;
		}
		case 1: {
			text(u8"二、成績、理智與道具", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			card(70, 145, 300, 300);
			text(u8"成績", 185, 157, al_map_rgb(255, 225, 120),
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text("A+  A  A-  B+  B  B-", 185, 204,
				al_map_rgb(125, 240, 170), FC->cascadia_mono[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			text("C+  C  C-  F", 185, 242,
				al_map_rgb(255, 135, 135), FC->cascadia_mono[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			text(u8"受擊時下降一個等級；F 代表不及格。",
				185, 274, muted_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);

			card(325, 145, 730, 300);
			text(u8"理智 SAN", 527, 157, al_map_rgb(155, 215, 255),
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"清醒 → 平靜 → 疲憊 → 痛苦 → 混亂",
				527, 204, text_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			text(u8"彈幕也會削弱理智；低理智可能隨機觸發",
				527, 240, text_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			text(u8"三秒操作顛倒或畫面干擾。",
				527, 272, al_map_rgb(255, 150, 175),
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);

			card(70, 325, 730, 470, al_map_rgb(125, 185, 120));
			text(u8"eeclass 商店", 92, 337, accent_color,
				FC->chinese[FontSize::MEDIUM]);
			ALLEGRO_FONT *small = FC->chinese_bold[FontSize::SMALL];
			al_draw_textf(small, text_color, 92, 373, ALLEGRO_ALIGN_LEFT,
				u8"開局有 %d Token，每通過一個一般關卡可再獲得 %d Token。",
				Player::initial_time_tokens, Player::level_clear_token_reward);
			al_draw_textf(small, title_color, 92, 402, ALLEGRO_ALIGN_LEFT,
				u8"理智 +%d 階　%d Token",
				Player::sanity_recovery_steps, Player::san_recovery_cost);
			al_draw_textf(small, title_color, 305, 402, ALLEGRO_ALIGN_LEFT,
				u8"考古題 1 份　%d Token", Player::past_exam_cost);
			al_draw_textf(small, title_color, 520, 402, ALLEGRO_ALIGN_LEFT,
				u8"通關　%d Token", Player::game_clear_cost);
			al_draw_textf(small, text_color, 92, 431, ALLEGRO_ALIGN_LEFT,
				u8"考古題最多持有 %d 份。受擊時自動消耗 1 份，抵擋該次攻擊並提供三秒無敵。",
				Player::max_past_exams);
			break;
		}
		case 2: {
			text(u8"三、一般彈幕", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			card(70, 145, 300, 440);
			image_fit(rule_flappy_left_image, 135, 230, 105, 150);
			image_fit(rule_flappy_right_image, 235, 230, 105, 150);
			text(u8"牆型 / Flappy", 185, 325, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"穿過程式碼牆的缺口；", 185, 368, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"牆體本身具有碰撞傷害。", 185, 400, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);

			card(320, 145, 515, 440);
			const char *code_words[] = {"cout", "if", "scanf", "struct"};
			for(int i = 0; i < 4; ++i) {
				al_draw_text(FC->cascadia_mono[FontSize::SMALL],
					i % 2 ? al_map_rgb(255, 185, 110) : al_map_rgb(120, 220, 255),
					347 + (i % 2) * 78, 190 + (i / 2) * 47,
					ALLEGRO_ALIGN_LEFT, code_words[i]);
			}
			text(u8"瞄準程式碼", 417, 325, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"生成時鎖定愛心位置，", 417, 368, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"射出後不會繼續追蹤。", 417, 400, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);

			card(535, 145, 730, 440);
			for(int i = 0; i < 4; ++i) {
				const float angle = -0.55f + i * 0.35f;
				const float x2 = 620 + std::cos(angle) * 68;
				const float y2 = 235 + std::sin(angle) * 68;
				al_draw_line(560, 235, x2, y2,
					al_map_rgb(255, 115, 125), 4);
				al_draw_filled_circle(x2, y2, 7, al_map_rgb(255, 180, 90));
			}
			text(u8"掃射 / 開花", 632, 325, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"從邊緣連射或由一點", 632, 368, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"向外散射，觀察空隙閃避。", 632, 400, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			break;
		}
		case 3: {
			text(u8"四、特殊攻擊", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			card(70, 145, 235, 445);
			image_fit(rule_bus_image, 152, 230, 120, 145);
			text(u8"大運", 152, 318, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"從隨機高度探頭，", 152, 361, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"接著高速橫越畫面。", 152, 393, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);

			card(250, 145, 415, 445);
			image_fit(rule_imposter_image, 332, 230, 120, 145);
			text(u8"Imposter", 332, 318, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"會持續追蹤愛心，", 332, 361, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"必須不斷改變路線。", 332, 393, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);

			card(430, 145, 595, 445);
			al_draw_circle(512, 235, 62, al_map_rgba(255, 45, 55, 210), 7);
			al_draw_circle(512, 235, 43, al_map_rgba(255, 95, 75, 155), 3);
			text(u8"失控古代魔法", 512, 318, title_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"紅圈警告三秒後，", 512, 361, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"區域內會持續受傷。", 512, 393, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);

			card(610, 145, 730, 445);
			ALLEGRO_BITMAP *cat_frame = rule_cat_animation
				? algif_get_bitmap(rule_cat_animation, al_get_time()) : nullptr;
			image_fit(cat_frame, 670, 230, 95, 130);
			text(u8"旋轉貓咪", 670, 318, title_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"在邊緣反彈，", 670, 361, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			text(u8"注意它的折返。", 670, 393, text_color,
				FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_CENTRE);
			break;
		}
		case 4: {
			text(u8"五、夢裡什麼都有", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			al_draw_textf(FC->chinese_bold[FontSize::SMALL], accent_color,
				725, 112, ALLEGRO_ALIGN_RIGHT,
				u8"入夢花費 %d Token，無傷完成可恢復 %d 階理智。",
				dream_event_token_cost, dream_sanity_reward);
			card(70, 145, 385, 455);
			al_draw_rectangle(110, 185, 345, 300,
				al_map_rgb(135, 205, 255), 4);
			image_fit(rule_hero_image, 225, 243, 32, 32);
			al_draw_filled_rectangle(217, 206, 233, 225,
				al_map_rgb(120, 220, 255));
			al_draw_text(FC->cascadia_mono[FontSize::SMALL],
				al_map_rgb(255, 165, 95), 125, 230,
				ALLEGRO_ALIGN_LEFT, "if");
			al_draw_text(FC->cascadia_mono[FontSize::SMALL],
				al_map_rgb(255, 165, 95), 300, 250,
				ALLEGRO_ALIGN_LEFT, "++");
			text(u8"格擋事件", 227, 320, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"用 WASD 或方向鍵改變擋板方向，",
				227, 365, text_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			text(u8"阻擋高速飛來的程式碼字母。",
				227, 400, text_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);

			card(415, 145, 730, 455);
			ALLEGRO_BITMAP *cat_frame = rule_cat_animation
				? algif_get_bitmap(rule_cat_animation, al_get_time()) : nullptr;
			image_fit(cat_frame, 572, 235, 145, 150);
			text(u8"彈跳貓事件", 572, 320, title_color,
				FC->chinese[FontSize::MEDIUM], ALLEGRO_ALIGN_CENTRE);
			text(u8"用 WASD 閃避；每次反彈會加速並產生分身，",
				572, 365, text_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			text(u8"場上最多五隻。撐到時間結束即可。",
				572, 400, accent_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			break;
		}
		case 5: {
			text(u8"六、完整操作方式", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			struct HelpLine { const char *key; const char *action; };
			static constexpr HelpLine left[] = {
				{"W / A / S / D", u8"移動愛心"},
				{u8"WASD", u8"夢境格擋方向"},
				{u8"滑鼠左鍵", u8"點按按鈕、App 與商品"},
				{u8"右上齒輪", u8"隨時開啟設定"}
			};
			static constexpr HelpLine right[] = {
				{"NEW GAME", u8"開始新遊戲"},
				{"LOAD GAME", u8"讀取三個存檔欄位"},
				{"SAVE GAME", u8"儲存目前進度"},
				{"DELETE", u8"刪除指定存檔"}
			};
			auto draw_lines = [&](const auto &lines, float x) {
				float y = 155.0f;
				for(const HelpLine &line : lines) {
					card(x, y, x + 305, y + 43);
					text(line.key, x + 15, y + 11, title_color,
						FC->chinese[FontSize::SMALL]);
					text(line.action, x + 290, y + 11, text_color,
						FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_RIGHT);
					y += 55.0f;
				}
			};
			draw_lines(left, 70);
			draw_lines(right, 425);
			text(u8"受擊後有兩秒無敵時間，期間愛心會閃爍。",
				400, 488, accent_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			break;
		}
		case 6: {
			text(u8"七、音樂致謝", 72, 105, heading_color,
				FC->chinese[FontSize::MEDIUM]);
			text("MUSIC TRIBUTE", 728, 114, muted_color,
				FC->cascadia_mono[FontSize::SMALL], ALLEGRO_ALIGN_RIGHT);

			struct MusicCredit {
				const char *scene;
				const char *title;
				const char *artist;
			};
			static constexpr MusicCredit credits[] = {
				{u8"主選單與準備畫面", u8"Gymnopédie No. 1",
					u8"作曲 Erik Satie　鋼琴 Robin Alciatore"},
				{u8"一般戰鬥", "Citadel", "Boom Kitty & Waterflame"},
				{u8"格擋夢境", "Invincible", "DEAF KEV  /  NoCopyrightSounds"},
				{u8"彈跳貓夢境", "OIIA OIIA (Spinning Cat)", "W&W"}
			};
			float y = 146.0f;
			for(const MusicCredit &credit : credits) {
				card(70, y, 730, y + 70);
				// Record and label, drawn without extra image assets.
				const float cy = y + 35;
				al_draw_filled_circle(110, cy, 22, al_map_rgb(13, 18, 30));
				al_draw_circle(110, cy, 17, al_map_rgb(65, 89, 115), 1);
				al_draw_filled_circle(110, cy, 9, title_color);
				al_draw_filled_circle(110, cy, 3, al_map_rgb(13, 18, 30));
				text(credit.title, 151, y + 7, text_color,
					FC->chinese[FontSize::MEDIUM]);
				text(credit.artist, 152, y + 43, muted_color);
				text(credit.scene, 708, y + 27, accent_color,
					FC->chinese[FontSize::SMALL], ALLEGRO_ALIGN_RIGHT);
				y += 79;
			}
			text(u8"感謝所有作曲家與演奏者，陪我們一起撐過期末。",
				400, 471, title_color, FC->chinese[FontSize::SMALL],
				ALLEGRO_ALIGN_CENTRE);
			break;
		}
	}

	help_previous_button->set_enabled(help_page > 0);
	help_next_button->set_enabled(help_page + 1 < rule_book_page_count);
	help_previous_button->draw();
	help_back_button->draw();
	help_next_button->draw();
}

Game::~Game() {
	if(start_music) al_stop_sample_instance(start_music);
	if(level_music) al_stop_sample_instance(level_music);
	delete start_button;
	delete load_game_button;
	delete level_designer_button;
	delete developer_mode_button;
	delete developer_grade_button;
	delete developer_sanity_button;
	delete developer_tokens_button;
	delete developer_grade_down_button;
	delete developer_grade_up_button;
	delete developer_sanity_down_button;
	delete developer_sanity_up_button;
	delete developer_skip_button;
	delete developer_collapse_button;
	delete developer_expand_button;
	delete developer_close_button;
	delete level_designer_page;
	delete settings_button;
	delete resume_button;
	delete volume_down_button;
	delete volume_up_button;
	delete help_button;
	delete help_back_button;
	delete help_previous_button;
	delete help_next_button;
	delete menu_button;
	delete exit_game_button;
	delete shop_app_button;
	delete event_app_button;
	delete shop_back_button;
	delete buy_san_button;
	delete buy_exam_button;
	delete buy_clear_button;
	delete next_level_button;
	delete save_game_button;
	delete restart_button;
	delete save_slot_back_button;
	for(Button *button : save_slot_buttons) delete button;
	for(Button *button : delete_slot_buttons) delete button;
	if(video_player) video_player->stop();
	if(level_background_video) level_background_video->stop();
	VideoCenter::get_instance()->clear();
	if(al_is_video_addon_initialized()) al_shutdown_video_addon();
	if(virtual_canvas) al_destroy_bitmap(virtual_canvas);
	if(display) al_destroy_display(display);
	if(timer) al_destroy_timer(timer);
	if(event_queue) al_destroy_event_queue(event_queue);
}
