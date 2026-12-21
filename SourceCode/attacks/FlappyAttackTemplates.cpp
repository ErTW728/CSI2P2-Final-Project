#include "FlappyAttackTemplates.h"
#include "FlappyAttack.h"
#include "../data/DataCenter.h"
#include "../Utils.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace {
	struct FlappyPreset
	{
		double length;
		double width;
		double gap_length;
		double gap_offset;
		Point velocity;
		double angle_degrees;
		int damage;
		int cooldown_frames;
	};

	constexpr size_t template_count =
		static_cast<size_t>(FlappyAttackTemplate::TEMPLATE_COUNT);
	const std::array<FlappyPreset, template_count> presets{{
		{850, 27, 180,   0, Point{-100.0,  0.0},  90, 18, 30},
		{850, 28, 150, -95, Point{-100.0,  0.0},  90, 18, 30},
		{850, 28, 150,  95, Point{-100.0,  0.0},  90, 18, 30},
		{880, 30, 170, -35, Point{-105.0,  0.0},  72, 20, 30},
		{880, 30, 170,  35, Point{-105.0,  0.0}, 108, 20, 30},
		{850, 24, 115,   0, Point{-165.0,  0.0},  90, 24, 36},
		{850, 38, 235,   0, Point{-100.0,  0.0},  90, 15, 24},
		{850, 27, 175, -55, Point{ 100.0,  0.0},  90, 18, 30},
		{850, 28, 165,  45, Point{   0.0,100.0},   0, 18, 30},
		{850, 28, 165, -45, Point{   0.0,-100.0},  0, 18, 30},
		{900, 30, 145, -70, Point{-115.0, 42.0},  62, 22, 32},
		{900, 30, 145,  70, Point{ 115.0,-42.0},  62, 22, 32}
	}};

	constexpr double pi = 3.14159265358979323846;
	constexpr char first_image[] =
		"./assets/image/attacks/flappy-code-left.png";
	constexpr char second_image[] =
		"./assets/image/attacks/flappy-code-right.png";
}

std::unique_ptr<FlappyAttack>
FlappyAttackTemplates::create(
	FlappyAttackTemplate type,
	double transverse_ratio
) {
	const size_t index = static_cast<size_t>(type);
	GAME_ASSERT(index < presets.size(), "Unknown Flappy attack template.");
	const FlappyPreset &preset = presets[index];
	DataCenter *DC = DataCenter::get_instance();
	const double field_width = DC->game_field_width;
	const double field_height = DC->game_field_height;
	transverse_ratio = std::clamp(transverse_ratio, 0.0, 1.0);
	const double angle = preset.angle_degrees * pi / 180.0;
	const double half_x =
		std::abs(std::cos(angle)) * preset.length / 2.0 +
		std::abs(std::sin(angle)) * preset.width / 2.0;
	const double half_y =
		std::abs(std::sin(angle)) * preset.length / 2.0 +
		std::abs(std::cos(angle)) * preset.width / 2.0;

	Point position{field_width / 2.0, field_height / 2.0};
	if(std::abs(preset.velocity.x) >= std::abs(preset.velocity.y)) {
		position.x = preset.velocity.x < 0
			? field_width + half_x - 1.0
			: -half_x + 1.0;
		position.y = transverse_ratio * field_height;
	} else {
		position.x = transverse_ratio * field_width;
		position.y = preset.velocity.y < 0
			? field_height + half_y - 1.0
			: -half_y + 1.0;
	}

	return std::make_unique<FlappyAttack>(
		position,
		preset.length,
		preset.width,
		preset.gap_length,
		preset.gap_offset,
		preset.velocity,
		preset.angle_degrees,
		preset.damage,
		preset.cooldown_frames,
		first_image,
		second_image);
}

std::vector<FlappyAttackTemplate>
FlappyAttackTemplates::all() {
	std::vector<FlappyAttackTemplate> result;
	result.reserve(template_count);
	for(size_t i = 0; i < template_count; ++i)
		result.push_back(static_cast<FlappyAttackTemplate>(i));
	return result;
}
