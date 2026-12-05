#include "SweepAttackSequence.h"
#include "BulletSound.h"
#include "../bullets/TextBullet.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <allegro5/allegro_primitives.h>

namespace
{
	constexpr double pi = 3.14159265358979323846;
	constexpr double source_margin = 10.0;
}

SweepAttackSequence::SweepAttackSequence(
	double wave_interval_seconds,
	double first_delay_seconds,
	double sweep_duration_seconds,
	double shot_interval_seconds,
	double bullet_speed,
	int damage,
	double sweep_arc_degrees
) :
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	elapsed_frames(0),
	next_wave_frame(0),
	wave_interval_frames(1),
	sweep_duration_frames(1),
	shot_interval_frames(1),
	wave_elapsed_frames(0),
	next_shot_frame(0),
	shot_count(0),
	bullet_speed(std::max(1.0, bullet_speed)),
	damage(std::max(0, damage)),
	arc_radians(
		std::clamp(sweep_arc_degrees, 10.0, 160.0) * pi / 180.0),
	center_angle(0.0),
	reverse_sweep(false),
	active(false),
	source{0.0, 0.0}
{
	DataCenter *DC = DataCenter::get_instance();
	sweep_duration_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.1, sweep_duration_seconds) * DC->FPS)));
	wave_interval_frames = std::max(
		sweep_duration_frames + 1,
		static_cast<int>(std::round(
			std::max(0.2, wave_interval_seconds) * DC->FPS)));
	shot_interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.03, shot_interval_seconds) * DC->FPS)));
	next_wave_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, first_delay_seconds) * DC->FPS)));
}

void
SweepAttackSequence::update() {
	++elapsed_frames;
	if(!active && elapsed_frames >= next_wave_frame)
		start_wave();
	if(!active) return;

	if(wave_elapsed_frames >= sweep_duration_frames) {
		active = false;
		return;
	}
	if(wave_elapsed_frames >= next_shot_frame) {
		fire_bullet();
		next_shot_frame += shot_interval_frames;
	}
	++wave_elapsed_frames;
}

void
SweepAttackSequence::start_wave() {
	DataCenter *DC = DataCenter::get_instance();
	std::uniform_int_distribution<int> edge_distribution(0, 3);
	std::uniform_int_distribution<int> direction_distribution(0, 1);
	std::uniform_real_distribution<double> x_distribution(
		60.0,
		std::max(60.0, DC->game_field_width - 60.0));
	std::uniform_real_distribution<double> y_distribution(
		60.0,
		std::max(60.0, DC->game_field_height - 60.0));

	switch(edge_distribution(random_engine)) {
		case 0:
			source = Point{x_distribution(random_engine), source_margin};
			center_angle = pi / 2.0;
			break;
		case 1:
			source = Point{
				x_distribution(random_engine),
				DC->game_field_height - source_margin};
			center_angle = -pi / 2.0;
			break;
		case 2:
			source = Point{source_margin, y_distribution(random_engine)};
			center_angle = 0.0;
			break;
		default:
			source = Point{
				DC->game_field_width - source_margin,
				y_distribution(random_engine)};
			center_angle = pi;
			break;
	}

	reverse_sweep = direction_distribution(random_engine) != 0;
	wave_elapsed_frames = 0;
	next_shot_frame = 0;
	shot_count = 0;
	active = true;
	next_wave_frame = elapsed_frames + wave_interval_frames;
}

double
SweepAttackSequence::current_angle() const {
	const double progress = sweep_duration_frames <= 1
		? 0.0
		: std::clamp(
			static_cast<double>(wave_elapsed_frames) /
				(sweep_duration_frames - 1),
			0.0,
			1.0);
	const double start_angle = center_angle - arc_radians / 2.0;
	const double end_angle = center_angle + arc_radians / 2.0;
	return reverse_sweep
		? end_angle + (start_angle - end_angle) * progress
		: start_angle + (end_angle - start_angle) * progress;
}

void
SweepAttackSequence::fire_bullet() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	static const char *symbols[] = {
		">>", "++", "for", "if", "*", "fire", "[]", "{}"};
	std::uniform_int_distribution<int> symbol_distribution(0, 7);
	const double angle = current_angle();
	const Point target{
		source.x + std::cos(angle) * 100.0,
		source.y + std::sin(angle) * 100.0};
	DC->textBullets.emplace_back(new TextBullet{
		symbols[symbol_distribution(random_engine)],
		source,
		target,
		bullet_speed,
		damage,
		FC->cascadia_mono[FontSize::SMALL],
		al_map_rgb(255, 125, 70)});
	if(shot_count % 5 == 0) BulletSound::play_random();
	++shot_count;
}

void
SweepAttackSequence::draw() const {
	if(!active) return;
	const double angle = current_angle();
	const double direction_length = 30.0;
	al_draw_filled_circle(
		source.x,
		source.y,
		8.0,
		al_map_rgba(255, 120, 55, 220));
	al_draw_circle(
		source.x,
		source.y,
		12.0,
		al_map_rgba(255, 225, 150, 210),
		2.0f);
	al_draw_line(
		source.x,
		source.y,
		source.x + std::cos(angle) * direction_length,
		source.y + std::sin(angle) * direction_length,
		al_map_rgba(255, 210, 120, 220),
		3.0f);
}
