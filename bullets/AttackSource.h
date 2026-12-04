#ifndef ATTACKSOURCE_H_INCLUDED
#define ATTACKSOURCE_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"
#include <allegro5/bitmap.h>
#include <string>
#include <vector>

class AttackPattern;
class EnemyBullet;
struct ALGIF_ANIMATION;

/**
 * @brief A tower-like enemy object that emits bullets from its center.
 * @details An empty visual_path creates an invisible source. Non-GIF paths are
 *          loaded by ImageCenter, while .gif paths are loaded by GIFCenter.
 */
class AttackSource : public Object
{
public:
	AttackSource(
		const Point &center,
		double width,
		double height,
		AttackPattern *attack_pattern,
		int contact_damage,
		const std::string &visual_path = "",
		int contact_cooldown_frames = 30);
	~AttackSource();

	void update(const Point &target, std::vector<EnemyBullet*> &output);
	void draw() override;
	bool can_damage_hero() const { return contact_counter == 0; }
	void register_hero_contact();

	void set_position(const Point &center);
	void set_size(double width, double height);
	void set_attack_pattern(AttackPattern *attack_pattern);

	Point get_position() const;
	double get_width() const { return width; }
	double get_height() const { return height; }
	int get_contact_damage() const { return contact_damage; }
	int get_contact_cooldown_frames() const { return contact_cooldown_frames; }
	bool is_visible() const { return bitmap != nullptr || gif != nullptr; }
	const std::string &get_visual_path() const { return visual_path; }

private:
	void rebuild_collision_box(const Point &center);

	double width;
	double height;
	AttackPattern *attack_pattern;
	int contact_damage;
	int contact_cooldown_frames;
	int contact_counter;
	std::string visual_path;
	ALLEGRO_BITMAP *bitmap;
	ALGIF_ANIMATION *gif;
};

#endif
