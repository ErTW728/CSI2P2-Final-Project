#include "AttackSource.h"
#include "AttackPattern.h"
#include "../algif5/algif.h"
#include "../data/GIFCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Rectangle.h"
#include <algorithm>
#include <cctype>
#include <allegro5/allegro.h>

AttackSource::AttackSource(
	const Point &center,
	double width,
	double height,
	AttackPattern *attack_pattern,
	int contact_damage,
	const std::string &visual_path,
	int contact_cooldown_frames
) :
	width(std::max(0.0, width)),
	height(std::max(0.0, height)),
	attack_pattern(attack_pattern),
	contact_damage(std::max(0, contact_damage)),
	contact_cooldown_frames(std::max(0, contact_cooldown_frames)),
	contact_counter(0),
	visual_path(visual_path),
	bitmap(nullptr),
	gif(nullptr)
{
	rebuild_collision_box(center);
	if(visual_path.empty()) return;

	std::string extension;
	const size_t dot = visual_path.find_last_of('.');
	if(dot != std::string::npos)
		extension = visual_path.substr(dot);
	std::transform(
		extension.begin(), extension.end(), extension.begin(),
		[](unsigned char c) { return static_cast<char>(std::tolower(c)); });

	if(extension == ".gif")
		gif = GIFCenter::get_instance()->get(visual_path);
	else
		bitmap = ImageCenter::get_instance()->get(visual_path);
}

AttackSource::~AttackSource() {
	delete attack_pattern;
}

void
AttackSource::update(const Point &target, std::vector<EnemyBullet*> &output) {
	if(contact_counter > 0) --contact_counter;
	if(attack_pattern)
		attack_pattern->update(get_position(), target, output);
}

void
AttackSource::draw() {
	ALLEGRO_BITMAP *frame = bitmap;
	if(gif) frame = algif_get_bitmap(gif, al_get_time());
	if(!frame || !shape) return;

	al_draw_scaled_bitmap(
		frame,
		0, 0,
		al_get_bitmap_width(frame),
		al_get_bitmap_height(frame),
		shape->center_x() - width / 2.0,
		shape->center_y() - height / 2.0,
		width, height,
		0);
}

void
AttackSource::register_hero_contact() {
	contact_counter = contact_cooldown_frames;
}

void
AttackSource::set_position(const Point &center) {
	rebuild_collision_box(center);
}

void
AttackSource::set_size(double width, double height) {
	const Point center = get_position();
	this->width = std::max(0.0, width);
	this->height = std::max(0.0, height);
	rebuild_collision_box(center);
}

void
AttackSource::set_attack_pattern(AttackPattern *attack_pattern) {
	if(this->attack_pattern == attack_pattern) return;
	delete this->attack_pattern;
	this->attack_pattern = attack_pattern;
}

Point
AttackSource::get_position() const {
	if(!shape) return Point{0, 0};
	return Point{shape->center_x(), shape->center_y()};
}

void
AttackSource::rebuild_collision_box(const Point &center) {
	shape.reset(new Rectangle{
		center.x - width / 2.0,
		center.y - height / 2.0,
		center.x + width / 2.0,
		center.y + height / 2.0});
}
