#ifndef FLAPPYATTACK_H_INCLUDED
#define FLAPPYATTACK_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"
#include <array>
#include <string>
#include <allegro5/bitmap.h>

/**
 * @brief A rectangle that may be rotated around its center.
 * @details Length follows the local long axis; width follows its perpendicular
 *          axis. Collision with axis-aligned rectangles uses SAT.
 */
class RotatedHitbox
{
public:
	RotatedHitbox();
	RotatedHitbox(
		const Point &center,
		double length,
		double width,
		double angle_radians);

	bool overlaps(const Shape &shape) const;
	std::array<Point, 4> corners() const;

	const Point &get_position() const { return center; }
	double get_length() const { return length; }
	double get_width() const { return width; }
	double get_angle_radians() const { return angle_radians; }

private:
	Point center;
	double length;
	double width;
	double angle_radians;
};

/**
 * @brief A Flappy-style moving wall with two damaging hitboxes and one gap.
 */
class FlappyAttack : public Object
{
public:
	FlappyAttack(
		const Point &position,
		double length,
		double width,
		double gap_length,
		double gap_offset,
		const Point &velocity,
		double angle_degrees,
		int damage,
		int damage_cooldown_frames = 30,
		const std::string &first_image_path = "",
		const std::string &second_image_path = "");

	void update(double fps);
	void draw() override;
	bool hits(const Shape &target) const;
	bool target_in_gap(const Shape &target) const;
	bool is_outside(double field_width, double field_height) const;
	bool can_damage() const { return damage_counter == 0; }
	void register_damage();

	void set_position(const Point &position);
	void set_velocity(const Point &velocity) { this->velocity = velocity; }
	void set_angle_degrees(double angle_degrees);
	void set_gap(double gap_length, double gap_offset);

	const Point &get_position() const { return position; }
	const Point &get_velocity() const { return velocity; }
	double get_length() const { return length; }
	double get_width() const { return width; }
	double get_gap_length() const { return gap_length; }
	double get_gap_offset() const { return gap_offset; }
	double get_angle_degrees() const;
	int get_damage() const { return damage; }
	const std::array<RotatedHitbox, 2> &get_attack_hitboxes() const {
		return attack_hitboxes;
	}
	const RotatedHitbox &get_gap_hitbox() const { return gap_hitbox; }

private:
	void rebuild_hitboxes();

	Point position;
	Point velocity;
	double length;
	double width;
	double gap_length;
	double gap_offset;
	double angle_radians;
	int damage;
	int damage_cooldown_frames;
	int damage_counter;
	std::array<ALLEGRO_BITMAP*, 2> images;
	std::array<RotatedHitbox, 2> attack_hitboxes;
	RotatedHitbox gap_hitbox;
};

#endif
