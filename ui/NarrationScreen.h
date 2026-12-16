#ifndef NARRATION_SCREEN_H_INCLUDED
#define NARRATION_SCREEN_H_INCLUDED

#include <allegro5/allegro_font.h>
#include <string>
#include <vector>

/**
 * @brief A reusable black narration screen with centered white subtitles.
 * @details This component is intentionally independent from Game's state
 *          machine. A future narration state can call start(), update(), and
 *          draw() without changing the existing game flow now.
 */
class NarrationScreen
{
public:
	void start(const std::string &subtitle, double duration_seconds = 3.0);
	void update();
	void draw() const;
	void advance_line();
	void stop();

	void set_font(ALLEGRO_FONT *subtitle_font) { font = subtitle_font; }
	bool is_active() const { return active; }
	bool is_finished() const { return finished; }
	const std::string &get_subtitle() const { return subtitle; }

private:
	std::string subtitle;
	std::vector<std::string> lines;
	std::vector<int> reveal_frames;
	ALLEGRO_FONT *font = nullptr;
	int elapsed_frames = 0;
	int duration_frames = 0;
	int visible_line_count = 0;
	bool active = false;
	bool finished = false;
};

#endif
