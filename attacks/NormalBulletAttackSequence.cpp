#include "NormalBulletAttackSequence.h"
#include "../bullets/TextBullet.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../main_character.h"
#include "BulletSound.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>

namespace
{
	constexpr double pi = 3.14159265358979323846;
}

NormalBulletAttackSequence::NormalBulletAttackSequence(
	double interval_seconds,
	double first_delay_seconds
) :
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	elapsed_frames(0),
	interval_frames(1),
	next_spawn_frame(0),
	spawn_bonus_next(false) {
	DataCenter *DC = DataCenter::get_instance();
	interval_frames = std::max(1, static_cast<int>(std::round(
		std::max(0.1, interval_seconds) * DC->FPS)));
	next_spawn_frame = std::max(0, static_cast<int>(std::round(
		std::max(0.0, first_delay_seconds) * DC->FPS)));
}

void
NormalBulletAttackSequence::update() {
	++elapsed_frames;
	if(elapsed_frames < next_spawn_frame) return;

	if(spawn_bonus_next)
		spawn_bonus();
	else
		spawn_flower();
	spawn_bonus_next = !spawn_bonus_next;
	next_spawn_frame += interval_frames;
}

Point
NormalBulletAttackSequence::random_spawn_point(
	double minimum_hero_distance
) {
	DataCenter *DC = DataCenter::get_instance();
	const double margin = 80.0;
	std::uniform_real_distribution<double> x_distribution(
		margin,
		std::max(margin, DC->game_field_width - margin));
	std::uniform_real_distribution<double> y_distribution(
		margin,
		std::max(margin, DC->game_field_height - margin));

	Point farthest{x_distribution(random_engine), y_distribution(random_engine)};
	double farthest_distance_squared = -1.0;
	for(int attempt = 0; attempt < 32; ++attempt) {
		Point candidate{x_distribution(random_engine), y_distribution(random_engine)};
		if(!DC->hero || !DC->hero->shape) return candidate;
		const double dx = candidate.x - DC->hero->shape->center_x();
		const double dy = candidate.y - DC->hero->shape->center_y();
		const double distance_squared = dx * dx + dy * dy;
		if(distance_squared >= minimum_hero_distance * minimum_hero_distance)
			return candidate;
		if(distance_squared > farthest_distance_squared) {
			farthest = candidate;
			farthest_distance_squared = distance_squared;
		}
	}
	return farthest;
}

void
NormalBulletAttackSequence::spawn_flower() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const Point start = random_spawn_point(170.0);
	const std::string symbols[] = {
		"for", "if", "while", "int", "++", "{}", "return", ";"};
	constexpr int bullet_count = 20;
	BulletSound::play_random();
	for(int i = 0; i < bullet_count; ++i) {
		const double angle = 2.0 * pi * i / bullet_count;
		const Point direction_target{
			start.x + std::cos(angle) * 100.0,
			start.y + std::sin(angle) * 100.0};
		DC->textBullets.emplace_back(new TextBullet{
			symbols[i % 8],
			start,
			direction_target,
			105.0,
			7,
			FC->cascadia_mono[FontSize::SMALL],
			al_map_rgb(255, 215, 70)});
	}
}

void
NormalBulletAttackSequence::spawn_bonus() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const Point start = random_spawn_point(120.0);
	std::uniform_real_distribution<double> angle_distribution(0.0, 2.0 * pi);
	const double angle = angle_distribution(random_engine);
	const Point initial_target{
		start.x + std::cos(angle) * 100.0,
		start.y + std::sin(angle) * 100.0};
	DC->textBullets.emplace_back(new TextBullet{
		"+HP",
		start,
		initial_target,
		55.0,
		15,
		FC->cascadia_mono[FontSize::MEDIUM],
		al_map_rgb(80, 255, 120),
		TextBulletEffect::HEAL_HP,
		TextBulletMovement::BROWNIAN});
	BulletSound::play_random();
}
