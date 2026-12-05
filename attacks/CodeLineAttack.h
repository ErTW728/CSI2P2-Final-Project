#ifndef CODE_LINE_ATTACK_H_INCLUDED
#define CODE_LINE_ATTACK_H_INCLUDED

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>

struct CodeTokenSpec
{
	std::string text;
	ALLEGRO_COLOR color;
};

/**
 * @brief Displays one code line and launches each token as a text bullet.
 */
class CodeLineAttack
{
public:
	CodeLineAttack(
		std::vector<CodeTokenSpec> tokens,
		double y,
		double launch_delay_seconds,
		double launch_interval_seconds,
		double bullet_speed,
		int bullet_damage,
		double horizontal_speed = 0.0,
		double movement_left = 0.0,
		double movement_right = 0.0,
		double vertical_speed = 0.0,
		double movement_top = 0.0,
		double movement_bottom = 0.0);

	void update();
	void draw() const;
	bool is_finished() const;
	void set_horizontal_motion(
		double speed,
		double movement_left,
		double movement_right);
	void set_vertical_motion(
		double speed,
		double movement_top,
		double movement_bottom);
	void set_position(
		double center_x,
		double line_y,
		bool move_motion_bounds = true);
	void constrain_to_area(double width, double height);
	double get_center_x() const { return line_center_x; }
	double get_line_y() const { return y; }
	double get_horizontal_speed() const { return horizontal_speed; }
	double get_movement_left() const { return movement_left; }
	double get_movement_right() const { return movement_right; }
	double get_vertical_speed() const { return vertical_speed; }
	double get_movement_top() const { return movement_top; }
	double get_movement_bottom() const { return movement_bottom; }

private:
	struct Token
	{
		CodeTokenSpec spec;
		double offset_x;
		bool launched;
	};

	std::vector<Token> tokens;
	double y;
	double line_center_x;
	double line_width;
	double horizontal_speed;
	double movement_left;
	double movement_right;
	double vertical_speed;
	double movement_top;
	double movement_bottom;
	int elapsed_frames;
	int launch_delay_frames;
	int launch_interval_frames;
	size_t next_token;
	double bullet_speed;
	int bullet_damage;
	ALLEGRO_FONT *line_font;
	ALLEGRO_FONT *bullet_font;
};

#endif
