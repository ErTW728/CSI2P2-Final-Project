#ifndef PREPARATION_EVENT_H_INCLUDED
#define PREPARATION_EVENT_H_INCLUDED

#include "../algif5/algif.h"
#include <allegro5/allegro_audio.h>
#include <random>
#include <string>
#include <vector>

/** @brief Random dream events launched from the Preparation app. */
class PreparationEvent
{
public:
	static constexpr double arena_left = 345.0;
	static constexpr double arena_top = 245.0;
	static constexpr double arena_right = 455.0;
	static constexpr double arena_bottom = 355.0;

	PreparationEvent();
	~PreparationEvent();

	void start_random();
	void update();
	void draw() const;
	void stop();
	bool is_finished() const;
	bool has_failed() const { return failed; }
	bool is_active() const { return active; }
	bool allows_hero_movement() const;
	bool is_block_event() const;

private:
	enum class EventType {
		BLOCK,
		BOUNCING_CAT,
		COUNT
	};

	enum class Direction {
		UP,
		RIGHT,
		DOWN,
		LEFT
	};

	struct BlockProjectile {
		Direction from;
		double x;
		double y;
		double speed;
		std::string text;
	};

	struct DreamCat {
		double x;
		double y;
		double vx;
		double vy;
		double size;
		double angle;
		double angular_speed;
	};

	void start_block_event();
	void start_cat_event();
	void update_block_event();
	void update_cat_event();
	void update_shield_direction();
	void update_projectiles();
	void spawn_projectile();
	void draw_block_event() const;
	void draw_cat_event() const;
	void draw_countdown() const;
	void draw_shield(double center_x, double center_y) const;
	void clear_external_text_bullets();

	std::mt19937 random_engine;
	EventType active_type;
	std::vector<BlockProjectile> projectiles;
	std::vector<DreamCat> cats;
	ALGIF_ANIMATION *cat_animation;
	ALLEGRO_SAMPLE_INSTANCE *block_music;
	ALLEGRO_SAMPLE_INSTANCE *cat_music;
	Direction shield_direction;
	int elapsed_frames;
	int event_end_frame;
	int warmup_frames;
	int spawn_interval_frames;
	int next_spawn_frame;
	bool active;
	bool failed;
};

#endif
