#ifndef BUS_ATTACK_H_INCLUDED
#define BUS_ATTACK_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"
#include <allegro5/bitmap.h>
#include <string>

/**
 * @brief A huge bus that crosses the playfield horizontally without tracking.
 */
class BusAttack : public Object
{
public:
	static constexpr const char *default_image_path =
		"./assets/image/vehicles/bus-top-down.png";

	BusAttack(
		const std::string &image_path,
		double length,
		double width,
		double speed,
		int damage);

	void update(double fps);
	void draw() override;
	bool hits(const Shape &target) const;
	bool is_outside(double field_width) const;
	bool can_damage() const { return !has_damaged; }
	void register_damage() { has_damaged = true; }

	int get_damage() const { return damage; }
	const Point &get_position() const { return position; }
	const Point &get_velocity() const { return velocity; }

private:
	void rebuild_hitbox();

	ALLEGRO_BITMAP *image;
	Point position;
	Point velocity;
	double length;
	double width;
	double angle_radians;
	double cruise_speed;
	double acceleration;
	double field_width;
	int damage;
	bool has_damaged;
};

#endif
