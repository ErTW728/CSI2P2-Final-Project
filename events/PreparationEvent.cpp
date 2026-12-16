#include "PreparationEvent.h"
#include "../attacks/BouncingCatAttack.h"
#include "../attacks/BulletSound.h"
#include "../bullets/TextBullet.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/GIFCenter.h"
#include "../data/SoundCenter.h"
#include "../main_character.h"
#include <allegro5/allegro_primitives.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

namespace {
	constexpr double pi = 3.14159265358979323846;
	constexpr double event_seconds = 12.0;
	constexpr double warmup_seconds = 3.0;
	constexpr double spawn_interval_seconds = 0.55;
	constexpr double projectile_speed = 250.0;
	constexpr double shield_radius = 30.0;
	constexpr double projectile_spawn_left = 170.0;
	constexpr double projectile_spawn_right = 630.0;
	constexpr double projectile_spawn_top = 70.0;
	constexpr double projectile_spawn_bottom = 530.0;
	constexpr double cat_initial_speed = 190.0;
	constexpr double cat_speed_multiplier = 1.20;
	constexpr double cat_maximum_speed = 450.0;
	constexpr double cat_size = 68.0;
	constexpr std::size_t maximum_cat_count = 5;
	constexpr char block_music_path[] =
		"./assets/sound/events/block-dream-music.ogg";
	constexpr float block_music_gain = 0.55f;
	constexpr double block_music_fade_seconds = 0.45;
	constexpr char cat_music_path[] =
		"./assets/sound/events/bouncing-cat-music.ogg";
	constexpr float cat_music_gain = 0.70f;
	constexpr double cat_music_fade_seconds = 0.45;
	const char *code_symbols[] = {
		"i", "f", "{", "}", ";", "=", "+", "-", "*", "()"
	};

	ALLEGRO_COLOR dj_color(
		double hue, double saturation, double value, double alpha
	) {
		hue = std::fmod(hue, 360.0);
		if(hue < 0.0) hue += 360.0;
		saturation = std::clamp(saturation, 0.0, 1.0);
		value = std::clamp(value, 0.0, 1.0);
		alpha = std::clamp(alpha, 0.0, 1.0);
		const double chroma = value * saturation;
		const double x = chroma *
			(1.0 - std::abs(std::fmod(hue / 60.0, 2.0) - 1.0));
		const double match = value - chroma;
		double red = 0.0;
		double green = 0.0;
		double blue = 0.0;
		if(hue < 60.0) {
			red = chroma;
			green = x;
		} else if(hue < 120.0) {
			red = x;
			green = chroma;
		} else if(hue < 180.0) {
			green = chroma;
			blue = x;
		} else if(hue < 240.0) {
			green = x;
			blue = chroma;
		} else if(hue < 300.0) {
			red = x;
			blue = chroma;
		} else {
			red = chroma;
			blue = x;
		}
		return al_map_rgba_f(
			static_cast<float>(red + match),
			static_cast<float>(green + match),
			static_cast<float>(blue + match),
			static_cast<float>(alpha));
	}
}

PreparationEvent::PreparationEvent() :
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	active_type(EventType::BLOCK),
	cat_animation(nullptr),
	block_music(nullptr),
	cat_music(nullptr),
	shield_direction(Direction::UP),
	elapsed_frames(0),
	event_end_frame(1),
	warmup_frames(0),
	spawn_interval_frames(1),
	next_spawn_frame(0),
	active(false),
	failed(false) {
	SoundCenter::get_instance()->preload(block_music_path);
	SoundCenter::get_instance()->preload(cat_music_path);
}

PreparationEvent::~PreparationEvent() {
	stop();
}

void
PreparationEvent::start_random() {
	clear_external_text_bullets();
	projectiles.clear();
	cats.clear();
	DataCenter *DC = DataCenter::get_instance();
	std::uniform_int_distribution<int> event_distribution(
		0, static_cast<int>(EventType::COUNT) - 1);
	active_type = static_cast<EventType>(event_distribution(random_engine));
	elapsed_frames = 0;
	warmup_frames = std::max(0, static_cast<int>(std::round(
		warmup_seconds * DC->FPS)));
	event_end_frame = warmup_frames + std::max(1, static_cast<int>(std::round(
		event_seconds * DC->FPS)));
	spawn_interval_frames = std::max(1, static_cast<int>(std::round(
		spawn_interval_seconds * DC->FPS)));
	next_spawn_frame = warmup_frames;
	failed = false;
	active = true;

	if(active_type == EventType::BLOCK)
		start_block_event();
	else
		start_cat_event();
}

void
PreparationEvent::start_block_event() {
	shield_direction = Direction::UP;
	SoundCenter *SC = SoundCenter::get_instance();
	block_music = SC->play(block_music_path, ALLEGRO_PLAYMODE_LOOP);
	SC->fade_in(
		block_music, block_music_gain, block_music_fade_seconds);
}

void
PreparationEvent::start_cat_event() {
	cat_animation = GIFCenter::get_instance()->get(
		BouncingCatAttack::default_image_path);
	SoundCenter *SC = SoundCenter::get_instance();
	cat_music = SC->play(cat_music_path, ALLEGRO_PLAYMODE_LOOP);
	SC->fade_in(cat_music, cat_music_gain, cat_music_fade_seconds);
	DataCenter *DC = DataCenter::get_instance();
	if(DC->hero)
		DC->hero->set_movement_bounds(
			32.0, 42.0,
			DC->game_field_width - 32.0,
			DC->game_field_height - 32.0);
	std::uniform_real_distribution<double> angle_distribution(0.0, 2.0 * pi);
	std::uniform_real_distribution<double> x_distribution(90.0, 710.0);
	std::uniform_real_distribution<double> y_distribution(90.0, 510.0);
	double x = 100.0;
	double y = 100.0;
	for(int attempt = 0; attempt < 32; ++attempt) {
		x = x_distribution(random_engine);
		y = y_distribution(random_engine);
		const double dx = x - DC->game_field_width / 2.0;
		const double dy = y - DC->game_field_height / 2.0;
		if(dx * dx + dy * dy >= 180.0 * 180.0) break;
	}
	const double angle = angle_distribution(random_engine);
	cats.push_back(DreamCat{
		x,
		y,
		std::cos(angle) * cat_initial_speed,
		std::sin(angle) * cat_initial_speed,
		cat_size,
		0.0,
		250.0 * pi / 180.0});
}

void
PreparationEvent::update() {
	if(!active) return;
	++elapsed_frames;
	if(active_type == EventType::BLOCK)
		update_block_event();
	else
		update_cat_event();
}

void
PreparationEvent::update_block_event() {
	update_shield_direction();
	update_projectiles();
	while(elapsed_frames >= next_spawn_frame &&
		elapsed_frames < event_end_frame) {
		spawn_projectile();
		next_spawn_frame += spawn_interval_frames;
	}
}

void
PreparationEvent::update_shield_direction() {
	DataCenter *DC = DataCenter::get_instance();
	if(DC->key_state[ALLEGRO_KEY_W] || DC->key_state[ALLEGRO_KEY_UP])
		shield_direction = Direction::UP;
	else if(DC->key_state[ALLEGRO_KEY_D] || DC->key_state[ALLEGRO_KEY_RIGHT])
		shield_direction = Direction::RIGHT;
	else if(DC->key_state[ALLEGRO_KEY_S] || DC->key_state[ALLEGRO_KEY_DOWN])
		shield_direction = Direction::DOWN;
	else if(DC->key_state[ALLEGRO_KEY_A] || DC->key_state[ALLEGRO_KEY_LEFT])
		shield_direction = Direction::LEFT;
}

void
PreparationEvent::update_projectiles() {
	DataCenter *DC = DataCenter::get_instance();
	const double center_x = (arena_left + arena_right) / 2.0;
	const double center_y = (arena_top + arena_bottom) / 2.0;
	const double seconds_per_frame = 1.0 / std::max(1.0, DC->FPS);

	for(std::size_t i = 0; i < projectiles.size();) {
		BlockProjectile &projectile = projectiles[i];
		const double step = projectile.speed * seconds_per_frame;
		switch(projectile.from) {
			case Direction::UP: projectile.y += step; break;
			case Direction::RIGHT: projectile.x -= step; break;
			case Direction::DOWN: projectile.y -= step; break;
			case Direction::LEFT: projectile.x += step; break;
		}

		bool reached_shield = false;
		switch(projectile.from) {
			case Direction::UP:
				reached_shield = projectile.y >= center_y - shield_radius;
				break;
			case Direction::RIGHT:
				reached_shield = projectile.x <= center_x + shield_radius;
				break;
			case Direction::DOWN:
				reached_shield = projectile.y <= center_y + shield_radius;
				break;
			case Direction::LEFT:
				reached_shield = projectile.x >= center_x - shield_radius;
				break;
		}
		if(!reached_shield) {
			++i;
			continue;
		}

		if(shield_direction != projectile.from) {
			failed = true;
			projectiles.clear();
			return;
		}
		projectiles.erase(projectiles.begin() + i);
	}
}

void
PreparationEvent::spawn_projectile() {
	std::uniform_int_distribution<int> direction_distribution(0, 3);
	std::uniform_int_distribution<int> symbol_distribution(
		0, static_cast<int>(sizeof(code_symbols) / sizeof(code_symbols[0])) - 1);
	const Direction direction = static_cast<Direction>(
		direction_distribution(random_engine));
	const double center_x = (arena_left + arena_right) / 2.0;
	const double center_y = (arena_top + arena_bottom) / 2.0;
	BlockProjectile projectile{
		direction,
		center_x,
		center_y,
		projectile_speed,
		code_symbols[symbol_distribution(random_engine)]};
	switch(direction) {
		case Direction::UP: projectile.y = projectile_spawn_top; break;
		case Direction::RIGHT: projectile.x = projectile_spawn_right; break;
		case Direction::DOWN: projectile.y = projectile_spawn_bottom; break;
		case Direction::LEFT: projectile.x = projectile_spawn_left; break;
	}
	projectiles.push_back(std::move(projectile));
	BulletSound::play_random();
}

void
PreparationEvent::update_cat_event() {
	if(elapsed_frames < warmup_frames) return;
	DataCenter *DC = DataCenter::get_instance();
	if(!DC->hero || !DC->hero->shape) return;
	const double fps = std::max(1.0, DC->FPS);
	const double hero_x = DC->hero->shape->center_x();
	const double hero_y = DC->hero->shape->center_y();
	const std::size_t original_count = cats.size();
	std::vector<DreamCat> clones;
	std::uniform_real_distribution<double> angle_distribution(0.0, 2.0 * pi);
	std::uniform_int_distribution<int> spin_direction(0, 1);

	for(std::size_t i = 0; i < original_count; ++i) {
		DreamCat &cat = cats[i];
		cat.x += cat.vx / fps;
		cat.y += cat.vy / fps;
		cat.angle = std::fmod(cat.angle + cat.angular_speed / fps, 2.0 * pi);
		const double half_size = cat.size / 2.0;
		bool bounced = false;
		if(cat.x - half_size <= 0.0) {
			cat.x = half_size;
			cat.vx = std::abs(cat.vx);
			bounced = true;
		} else if(cat.x + half_size >= DC->game_field_width) {
			cat.x = DC->game_field_width - half_size;
			cat.vx = -std::abs(cat.vx);
			bounced = true;
		}
		if(cat.y - half_size <= 0.0) {
			cat.y = half_size;
			cat.vy = std::abs(cat.vy);
			bounced = true;
		} else if(cat.y + half_size >= DC->game_field_height) {
			cat.y = DC->game_field_height - half_size;
			cat.vy = -std::abs(cat.vy);
			bounced = true;
		}

		if(bounced) {
			const double old_speed = std::sqrt(
				cat.vx * cat.vx + cat.vy * cat.vy);
			const double new_speed = std::min(
				cat_maximum_speed,
				std::max(cat_initial_speed, old_speed * cat_speed_multiplier));
			if(old_speed > 0.0) {
				cat.vx = cat.vx / old_speed * new_speed;
				cat.vy = cat.vy / old_speed * new_speed;
			}
			if(cats.size() + clones.size() < maximum_cat_count) {
				const double direction = angle_distribution(random_engine);
				const double clone_padding = half_size + 12.0;
				clones.push_back(DreamCat{
					std::clamp(cat.x, clone_padding,
						DC->game_field_width - clone_padding),
					std::clamp(cat.y, clone_padding,
						DC->game_field_height - clone_padding),
					std::cos(direction) * new_speed,
					std::sin(direction) * new_speed,
					cat.size,
					cat.angle,
					(spin_direction(random_engine) == 0 ? -1.0 : 1.0) *
						std::abs(cat.angular_speed)});
			}
		}

		const double collision_half_size = cat.size * 0.34;
		if(std::abs(cat.x - hero_x) <= collision_half_size + 5.0 &&
			std::abs(cat.y - hero_y) <= collision_half_size + 5.0) {
			failed = true;
			cats.clear();
			return;
		}
	}
	cats.insert(cats.end(), clones.begin(), clones.end());
}

void
PreparationEvent::draw() const {
	if(active_type == EventType::BLOCK)
		draw_block_event();
	else
		draw_cat_event();
}

void
PreparationEvent::draw_block_event() const {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const double center_x = (arena_left + arena_right) / 2.0;
	const double center_y = (arena_top + arena_bottom) / 2.0;
	al_draw_filled_rectangle(
		0, 0, DC->window_width, DC->window_height,
		al_map_rgba(5, 8, 16, 235));
	al_draw_filled_rectangle(
		arena_left, arena_top, arena_right, arena_bottom,
		al_map_rgb(7, 10, 18));
	al_draw_rectangle(
		arena_left, arena_top, arena_right, arena_bottom,
		al_map_rgb(225, 235, 255), 4.0f);
	al_draw_circle(
		center_x, center_y, shield_radius + 10.0,
		al_map_rgba(45, 220, 105, 115), 1.5f);
	for(const BlockProjectile &projectile : projectiles) {
		al_draw_text(
			FC->cascadia_mono[FontSize::SMALL],
			al_map_rgb(215, 240, 255),
			projectile.x,
			projectile.y - 6.0,
			ALLEGRO_ALIGN_CENTRE,
			projectile.text.c_str());
	}
	draw_shield(center_x, center_y);
	const int remaining_frames = std::max(
		0, event_end_frame - std::max(elapsed_frames, warmup_frames));
	const int seconds = static_cast<int>(std::ceil(
		remaining_frames / std::max(1.0, DC->FPS)));
	al_draw_text(
		FC->cascadia_mono[FontSize::SMALL],
		al_map_rgb(205, 230, 250),
		DC->window_width / 2.0, 115,
		ALLEGRO_ALIGN_CENTRE,
		elapsed_frames < warmup_frames ? "READY" : "BLOCK THE CODE");
	al_draw_textf(
		FC->cascadia_mono[FontSize::SMALL],
		al_map_rgb(255, 225, 130),
		arena_right, 145,
		ALLEGRO_ALIGN_RIGHT,
		"%d", seconds);
	draw_countdown();
}

void
PreparationEvent::draw_cat_event() const {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const double fps = std::max(1.0, DC->FPS);
	const double time = elapsed_frames / fps;
	const double fast_hue = time * 540.0;
	const double beat = 0.5 + 0.5 * std::sin(time * 2.0 * pi * 2.0);
	const double arena_width = DC->game_field_width;
	const double arena_height = DC->game_field_height;
	al_draw_filled_rectangle(
		0, 0, DC->window_width, DC->window_height,
		al_map_rgba(4, 2, 14, 225));

	// A color-cycling floor grid gives the scene a moving club-light texture.
	for(int x = 40; x < static_cast<int>(arena_width); x += 48) {
		al_draw_line(
			x, 42.0, x, arena_height - 32.0,
			dj_color(fast_hue + x * 0.9, 0.9, 1.0, 0.16), 1.0f);
	}
	for(int y = 66; y < static_cast<int>(arena_height - 32.0); y += 42) {
		al_draw_line(
			32.0, y, arena_width - 32.0, y,
			dj_color(fast_hue - y * 1.1, 0.9, 1.0, 0.13), 1.0f);
	}

	// The colored strobe is capped at three pulses per second and kept
	// translucent. Fast hue rotation supplies the high-frequency DJ feeling.
	const double strobe_phase = std::fmod(time * 3.0, 1.0);
	if(strobe_phase < 0.18) {
		const double strobe_alpha =
			0.15 * (1.0 - strobe_phase / 0.18);
		al_draw_filled_rectangle(
			0, 0, DC->window_width, DC->window_height,
			dj_color(fast_hue + 90.0, 0.72, 1.0, strobe_alpha));
	}
	al_draw_rectangle(
		32, 42, DC->game_field_width - 32, DC->game_field_height - 32,
		dj_color(fast_hue, 0.9, 1.0, 1.0),
		static_cast<float>(3.0 + beat * 2.0));
	if(cat_animation) {
		ALLEGRO_BITMAP *frame = algif_get_bitmap(cat_animation, al_get_time());
		if(frame) {
			const double frame_width = al_get_bitmap_width(frame);
			const double frame_height = al_get_bitmap_height(frame);
			for(std::size_t i = 0; i < cats.size(); ++i) {
				const DreamCat &cat = cats[i];
				const double cat_hue = fast_hue + i * 73.0;
				const double aura_size = cat.size * (0.55 + beat * 0.12);
				al_draw_filled_circle(
					cat.x, cat.y, aura_size,
					dj_color(cat_hue, 1.0, 1.0, 0.13));
				al_draw_circle(
					cat.x, cat.y, aura_size + 5.0,
					dj_color(cat_hue + 120.0, 1.0, 1.0, 0.78), 2.0f);
				al_draw_scaled_rotated_bitmap(
					frame,
					frame_width / 2.0,
					frame_height / 2.0,
					cat.x,
					cat.y,
					cat.size / frame_width,
					cat.size / frame_height,
					cat.angle,
					0);
			}
		}
	}
	const int remaining_frames = std::max(
		0, event_end_frame - std::max(elapsed_frames, warmup_frames));
	const int seconds = static_cast<int>(std::ceil(
		remaining_frames / std::max(1.0, DC->FPS)));
	al_draw_text(
		FC->cascadia_mono[FontSize::SMALL],
		dj_color(fast_hue + 180.0, 0.55, 1.0, 1.0),
		DC->window_width / 2.0, 15,
		ALLEGRO_ALIGN_CENTRE,
		elapsed_frames < warmup_frames ? "READY" : "BOUNCING CAT DREAM");
	al_draw_textf(
		FC->cascadia_mono[FontSize::SMALL],
		al_map_rgb(255, 225, 130),
		DC->window_width - 45.0, 15,
		ALLEGRO_ALIGN_RIGHT,
		"%d   CATS: %d", seconds, static_cast<int>(cats.size()));
	draw_countdown();
}

void
PreparationEvent::draw_countdown() const {
	if(elapsed_frames >= warmup_frames) return;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const int remaining_frames = std::max(
		0, warmup_frames - elapsed_frames);
	const int countdown = std::max(1, static_cast<int>(std::ceil(
		remaining_frames / std::max(1.0, DC->FPS))));
	const double center_x = DC->game_field_width / 2.0;
	const double center_y = DC->game_field_height / 2.0;
	al_draw_filled_circle(
		center_x, center_y, 54.0,
		al_map_rgba(0, 0, 0, 175));
	al_draw_circle(
		center_x, center_y, 54.0,
		al_map_rgba(220, 235, 255, 210), 3.0f);
	al_draw_textf(
		FC->cascadia_mono[FontSize::LARGE],
		al_map_rgba(0, 0, 0, 210),
		center_x + 3.0, center_y - 23.0 + 3.0,
		ALLEGRO_ALIGN_CENTRE, "%d", countdown);
	al_draw_textf(
		FC->cascadia_mono[FontSize::LARGE],
		al_map_rgb(255, 235, 145),
		center_x, center_y - 23.0,
		ALLEGRO_ALIGN_CENTRE, "%d", countdown);
}

void
PreparationEvent::draw_shield(double center_x, double center_y) const {
	const ALLEGRO_COLOR shield_color = al_map_rgb(65, 125, 255);
	constexpr double half_length = 22.0;
	constexpr double thickness = 3.0;
	constexpr double offset = 31.0;
	switch(shield_direction) {
		case Direction::UP:
			al_draw_filled_rectangle(
				center_x - half_length, center_y - offset - thickness,
				center_x + half_length, center_y - offset,
				shield_color);
			break;
		case Direction::RIGHT:
			al_draw_filled_rectangle(
				center_x + offset, center_y - half_length,
				center_x + offset + thickness, center_y + half_length,
				shield_color);
			break;
		case Direction::DOWN:
			al_draw_filled_rectangle(
				center_x - half_length, center_y + offset,
				center_x + half_length, center_y + offset + thickness,
				shield_color);
			break;
		case Direction::LEFT:
			al_draw_filled_rectangle(
				center_x - offset - thickness, center_y - half_length,
				center_x - offset, center_y + half_length,
				shield_color);
			break;
	}
}

bool
PreparationEvent::is_finished() const {
	if(!active || failed || elapsed_frames < event_end_frame) return false;
	return active_type == EventType::BOUNCING_CAT || projectiles.empty();
}

bool
PreparationEvent::allows_hero_movement() const {
	return active_type == EventType::BOUNCING_CAT;
}

bool
PreparationEvent::is_block_event() const {
	return active_type == EventType::BLOCK;
}

void
PreparationEvent::stop() {
	if(block_music) {
		SoundCenter::get_instance()->fade_out(
			block_music, block_music_fade_seconds, true);
		block_music = nullptr;
	}
	if(cat_music) {
		SoundCenter::get_instance()->fade_out(
			cat_music, cat_music_fade_seconds, true);
		cat_music = nullptr;
	}
	projectiles.clear();
	cats.clear();
	DataCenter *DC = DataCenter::get_instance();
	if(DC->hero) DC->hero->reset_movement_bounds();
	clear_external_text_bullets();
	active = false;
}

void
PreparationEvent::clear_external_text_bullets() {
	DataCenter *DC = DataCenter::get_instance();
	for(TextBullet *bullet : DC->textBullets) delete bullet;
	DC->textBullets.clear();
}
