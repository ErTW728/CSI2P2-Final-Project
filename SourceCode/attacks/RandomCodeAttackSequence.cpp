#include "RandomCodeAttackSequence.h"
#include "CodeLineAttack.h"
#include "../data/DataCenter.h"
#include "../main_character.h"
#include <algorithm>
#include <chrono>
#include <cmath>

RandomCodeAttackSequence::RandomCodeAttackSequence(
	int wave_count,
	double level_duration_seconds,
	int attacks_per_wave,
	double minimum_hero_distance
) :
	random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count())),
	elapsed_frames(0),
	attacks_per_wave(std::max(1, attacks_per_wave)),
	minimum_hero_distance(std::max(0.0, minimum_hero_distance)),
	next_wave(0),
	next_template(0) {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<CodeAttackTemplate> candidates = CodeAttackTemplates::all();
	std::shuffle(candidates.begin(), candidates.end(), random_engine);
	const int requested_attack_count =
		std::max(0, wave_count) * this->attacks_per_wave;
	const int attack_count = std::clamp(
		requested_attack_count,
		0,
		static_cast<int>(candidates.size()));
	selected_templates.assign(
		candidates.begin(),
		candidates.begin() + attack_count);

	const int duration_frames = std::max(1, static_cast<int>(
		std::round(std::max(0.0, level_duration_seconds) * DC->FPS)));
	const int actual_wave_count = attack_count == 0
		? 0
		: (attack_count + this->attacks_per_wave - 1) /
			this->attacks_per_wave;
	for(int i = 0; i < actual_wave_count; ++i)
		spawn_frames.push_back(i * duration_frames / actual_wave_count);
}

RandomCodeAttackSequence::~RandomCodeAttackSequence() = default;

void
RandomCodeAttackSequence::update() {
	++elapsed_frames;
	while(next_wave < spawn_frames.size() &&
		elapsed_frames >= spawn_frames[next_wave])
		spawn_next_wave();

	for(auto &attack : active_attacks)
		attack->update();
	active_attacks.erase(
		std::remove_if(
			active_attacks.begin(),
			active_attacks.end(),
			[](const std::unique_ptr<CodeLineAttack> &attack) {
				return attack->is_finished();
			}),
		active_attacks.end());
}

void
RandomCodeAttackSequence::draw() const {
	for(const auto &attack : active_attacks)
		attack->draw();
}

void
RandomCodeAttackSequence::spawn_next_wave() {
	for(int i = 0;
		i < attacks_per_wave && next_template < selected_templates.size();
		++i) {
		active_attacks.emplace_back(create_positioned_attack(
			selected_templates[next_template]));
		++next_template;
	}
	++next_wave;
}

std::unique_ptr<CodeLineAttack>
RandomCodeAttackSequence::create_positioned_attack(
	CodeAttackTemplate type
) {
	DataCenter *DC = DataCenter::get_instance();
	std::uniform_real_distribution<double> x_distribution(
		0.0,
		DC->game_field_width);
	std::uniform_real_distribution<double> y_distribution(
		0.0,
		DC->game_field_height);
	auto create_candidate = [&]() {
		std::unique_ptr<CodeLineAttack> attack = CodeAttackTemplates::create(
			type,
			x_distribution(random_engine),
			y_distribution(random_engine));
		attack->constrain_to_area(
			DC->game_field_width,
			DC->game_field_height);
		return attack;
	};

	if(!DC->hero || !DC->hero->shape || minimum_hero_distance <= 0)
		return create_candidate();

	constexpr int max_attempts = 32;
	const double hero_x = DC->hero->shape->center_x();
	const double hero_y = DC->hero->shape->center_y();
	const double required_distance_squared =
		minimum_hero_distance * minimum_hero_distance;
	double farthest_distance_squared = -1.0;
	std::unique_ptr<CodeLineAttack> farthest_attack;

	for(int attempt = 0; attempt < max_attempts; ++attempt) {
		std::unique_ptr<CodeLineAttack> candidate = create_candidate();
		const double dx = candidate->get_center_x() - hero_x;
		const double dy = candidate->get_line_y() - hero_y;
		const double distance_squared = dx * dx + dy * dy;
		if(distance_squared >= required_distance_squared)
			return candidate;
		if(distance_squared > farthest_distance_squared) {
			farthest_distance_squared = distance_squared;
			farthest_attack = std::move(candidate);
		}
	}
	return farthest_attack;
}
