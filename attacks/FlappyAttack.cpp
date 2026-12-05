#include "FlappyAttack.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../shapes/Rectangle.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <allegro5/allegro_primitives.h>

namespace {
	constexpr double pi = 3.14159265358979323846;

	Point add(const Point &a, const Point &b) {
		return Point{a.x + b.x, a.y + b.y};
	}

	Point multiply(const Point &point, double scalar) {
		return Point{point.x * scalar, point.y * scalar};
	}

	double dot(const Point &a, const Point &b) {
		return a.x * b.x + a.y * b.y;
	}

	bool separated_on_axis(
		const std::array<Point, 4> &a,
		const std::array<Point, 4> &b,
		const Point &axis
	) {
		double min_a = std::numeric_limits<double>::max();
		double max_a = std::numeric_limits<double>::lowest();
		double min_b = std::numeric_limits<double>::max();
		double max_b = std::numeric_limits<double>::lowest();
		for(const Point &point : a) {
			const double projection = dot(point, axis);
			min_a = std::min(min_a, projection);
			max_a = std::max(max_a, projection);
		}
		for(const Point &point : b) {
			const double projection = dot(point, axis);
			min_b = std::min(min_b, projection);
			max_b = std::max(max_b, projection);
		}
		return max_a < min_b || max_b < min_a;
	}

	void draw_hitbox(const RotatedHitbox &hitbox, ALLEGRO_COLOR color, bool filled) {
		const auto corners = hitbox.corners();
		float vertices[8];
		for(size_t i = 0; i < corners.size(); ++i) {
			vertices[i * 2] = static_cast<float>(corners[i].x);
			vertices[i * 2 + 1] = static_cast<float>(corners[i].y);
		}
		if(filled)
			al_draw_filled_polygon(vertices, 4, color);
		else
			al_draw_polygon(vertices, 4, ALLEGRO_LINE_JOIN_ROUND, color, 2, 2);
	}

	bool draw_hitbox_image(
		const RotatedHitbox &hitbox,
		ALLEGRO_BITMAP *image
	) {
		if(!image || hitbox.get_length() <= 0 || hitbox.get_width() <= 0)
			return false;
		const double image_width = al_get_bitmap_width(image);
		const double image_height = al_get_bitmap_height(image);
		if(image_width <= 0 || image_height <= 0) return false;

		const Point &center = hitbox.get_position();
		const double width_scale = hitbox.get_width() / image_height;
		const double natural_tile_length = image_width * width_scale;
		const int tile_count = std::max(
			1,
			static_cast<int>(std::ceil(
				hitbox.get_length() / natural_tile_length)));
		const double tile_length = hitbox.get_length() / tile_count;
		const double scale = tile_length / image_width;
		const Point long_axis{
			std::cos(hitbox.get_angle_radians()),
			std::sin(hitbox.get_angle_radians())};

		for(int i = 0; i < tile_count; ++i) {
			const double offset =
				-hitbox.get_length() / 2.0 + tile_length * (i + 0.5);
			al_draw_scaled_rotated_bitmap(
				image,
				image_width / 2.0,
				image_height / 2.0,
				center.x + long_axis.x * offset,
				center.y + long_axis.y * offset,
				scale,
				scale,
				hitbox.get_angle_radians(),
				0);
		}
		return true;
	}
}

RotatedHitbox::RotatedHitbox() :
	center(0.0, 0.0), length(0), width(0), angle_radians(0) {
}

RotatedHitbox::RotatedHitbox(
	const Point &center,
	double length,
	double width,
	double angle_radians
) :
	center(center),
	length(std::max(0.0, length)),
	width(std::max(0.0, width)),
	angle_radians(angle_radians) {
}

std::array<Point, 4>
RotatedHitbox::corners() const {
	const Point long_axis{std::cos(angle_radians), std::sin(angle_radians)};
	const Point wide_axis{-std::sin(angle_radians), std::cos(angle_radians)};
	const Point long_half = multiply(long_axis, length / 2.0);
	const Point wide_half = multiply(wide_axis, width / 2.0);
	return {
		add(add(center, long_half), wide_half),
		add(add(center, long_half), multiply(wide_half, -1)),
		add(add(center, multiply(long_half, -1)), multiply(wide_half, -1)),
		add(add(center, multiply(long_half, -1)), wide_half)
	};
}

bool
RotatedHitbox::overlaps(const Shape &shape) const {
	const Point long_axis{std::cos(angle_radians), std::sin(angle_radians)};
	const Point wide_axis{-std::sin(angle_radians), std::cos(angle_radians)};

	if(shape.getType() == ShapeType::POINT) {
		const Point *point = static_cast<const Point*>(&shape);
		const Point delta{point->x - center.x, point->y - center.y};
		return std::abs(dot(delta, long_axis)) <= length / 2.0 &&
			std::abs(dot(delta, wide_axis)) <= width / 2.0;
	}

	if(shape.getType() == ShapeType::CIRCLE) {
		const Circle *circle = static_cast<const Circle*>(&shape);
		const Point delta{circle->x - center.x, circle->y - center.y};
		const double local_x = dot(delta, long_axis);
		const double local_y = dot(delta, wide_axis);
		const double closest_x =
			std::clamp(local_x, -length / 2.0, length / 2.0);
		const double closest_y =
			std::clamp(local_y, -width / 2.0, width / 2.0);
		const double dx = local_x - closest_x;
		const double dy = local_y - closest_y;
		return dx * dx + dy * dy <= circle->r * circle->r;
	}

	const Rectangle *rectangle = static_cast<const Rectangle*>(&shape);
	const std::array<Point, 4> rectangle_corners = {
		Point{rectangle->x1, rectangle->y1},
		Point{rectangle->x2, rectangle->y1},
		Point{rectangle->x2, rectangle->y2},
		Point{rectangle->x1, rectangle->y2}
	};
	const auto rotated_corners = corners();
	const std::array<Point, 4> axes = {
		long_axis,
		wide_axis,
		Point{1.0, 0.0},
		Point{0.0, 1.0}
	};
	for(const Point &axis : axes)
		if(separated_on_axis(rotated_corners, rectangle_corners, axis))
			return false;
	return true;
}

FlappyAttack::FlappyAttack(
	const Point &position,
	double length,
	double width,
	double gap_length,
	double gap_offset,
	const Point &velocity,
	double angle_degrees,
	int damage,
	int damage_cooldown_frames,
	const std::string &first_image_path,
	const std::string &second_image_path
) :
	position(position),
	velocity(velocity),
	length(std::max(0.0, length)),
	width(std::max(0.0, width)),
	gap_length(std::max(0.0, gap_length)),
	gap_offset(gap_offset),
	angle_radians(angle_degrees * pi / 180.0),
	damage(std::max(0, damage)),
	damage_cooldown_frames(std::max(0, damage_cooldown_frames)),
	damage_counter(0),
	images{nullptr, nullptr} {
	ImageCenter *IC = ImageCenter::get_instance();
	const int previous_bitmap_flags = al_get_new_bitmap_flags();
	al_set_new_bitmap_flags(
		previous_bitmap_flags | ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
	if(!first_image_path.empty()) images[0] = IC->get(first_image_path);
	if(!second_image_path.empty()) images[1] = IC->get(second_image_path);
	al_set_new_bitmap_flags(previous_bitmap_flags);
	rebuild_hitboxes();
}

void
FlappyAttack::update(double fps) {
	if(damage_counter > 0) --damage_counter;
	if(fps <= 0) return;
	position.x += velocity.x / fps;
	position.y += velocity.y / fps;
	rebuild_hitboxes();
}

void
FlappyAttack::draw() {
	for(size_t i = 0; i < attack_hitboxes.size(); ++i) {
		if(!draw_hitbox_image(attack_hitboxes[i], images[i]))
			draw_hitbox(
				attack_hitboxes[i],
				al_map_rgba(220, 40, 40, 190),
				true);
	}
}

bool
FlappyAttack::hits(const Shape &target) const {
	return attack_hitboxes[0].overlaps(target) ||
		attack_hitboxes[1].overlaps(target);
}

bool
FlappyAttack::target_in_gap(const Shape &target) const {
	return gap_hitbox.overlaps(target);
}

bool
FlappyAttack::is_outside(double field_width, double field_height) const {
	if(!shape) return true;
	const Rectangle *bounds = static_cast<const Rectangle*>(shape.get());
	return bounds->x2 < 0 || bounds->y2 < 0 ||
		bounds->x1 > field_width || bounds->y1 > field_height;
}

void
FlappyAttack::register_damage() {
	damage_counter = damage_cooldown_frames;
}

void
FlappyAttack::set_position(const Point &position) {
	this->position = position;
	rebuild_hitboxes();
}

void
FlappyAttack::set_angle_degrees(double angle_degrees) {
	angle_radians = angle_degrees * pi / 180.0;
	rebuild_hitboxes();
}

void
FlappyAttack::set_gap(double gap_length, double gap_offset) {
	this->gap_length = std::max(0.0, gap_length);
	this->gap_offset = gap_offset;
	rebuild_hitboxes();
}

double
FlappyAttack::get_angle_degrees() const {
	return angle_radians * 180.0 / pi;
}

void
FlappyAttack::rebuild_hitboxes() {
	gap_length = std::min(gap_length, length);
	const double max_gap_offset = (length - gap_length) / 2.0;
	gap_offset = std::clamp(gap_offset, -max_gap_offset, max_gap_offset);

	const Point long_axis{std::cos(angle_radians), std::sin(angle_radians)};
	const double gap_start = gap_offset - gap_length / 2.0;
	const double gap_end = gap_offset + gap_length / 2.0;
	const double first_length = gap_start + length / 2.0;
	const double second_length = length / 2.0 - gap_end;
	const double first_offset = -length / 2.0 + first_length / 2.0;
	const double second_offset = gap_end + second_length / 2.0;

	attack_hitboxes[0] = RotatedHitbox{
		add(position, multiply(long_axis, first_offset)),
		first_length, width, angle_radians};
	attack_hitboxes[1] = RotatedHitbox{
		add(position, multiply(long_axis, second_offset)),
		second_length, width, angle_radians};
	gap_hitbox = RotatedHitbox{
		add(position, multiply(long_axis, gap_offset)),
		gap_length, width, angle_radians};

	const RotatedHitbox full_hitbox{position, length, width, angle_radians};
	const auto full_corners = full_hitbox.corners();
	double min_x = full_corners[0].x;
	double max_x = full_corners[0].x;
	double min_y = full_corners[0].y;
	double max_y = full_corners[0].y;
	for(const Point &corner : full_corners) {
		min_x = std::min(min_x, corner.x);
		max_x = std::max(max_x, corner.x);
		min_y = std::min(min_y, corner.y);
		max_y = std::max(max_y, corner.y);
	}
	shape.reset(new Rectangle{min_x, min_y, max_x, max_y});
}
