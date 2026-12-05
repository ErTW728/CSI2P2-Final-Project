#ifndef VIDEOPLAYER_H_INCLUDED
#define VIDEOPLAYER_H_INCLUDED

#include <allegro5/allegro_video.h>
#include <string>

/**
 * @brief Owns one Allegro video and draws its current frame.
 */
class VideoPlayer
{
public:
	VideoPlayer();
	~VideoPlayer();

	bool load(const std::string &path);
	bool play(ALLEGRO_MIXER *mixer, bool loop = false);
	void stop();
	void update();
	void close();
	void set_paused(bool paused);
	void draw(double x, double y, double width, double height) const;

	bool is_open() const { return video != nullptr; }
	bool is_playing() const;
	bool is_paused() const { return paused; }
	bool is_finished() const;

private:
	ALLEGRO_VIDEO *video;
	bool started;
	bool paused;
	bool looping;
};

#endif
