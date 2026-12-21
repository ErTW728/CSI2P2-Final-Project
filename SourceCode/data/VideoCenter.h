#ifndef VIDEOCENTER_H_INCLUDED
#define VIDEOCENTER_H_INCLUDED

#include <allegro5/allegro_audio.h>
#include <map>
#include <string>

class VideoPlayer;

/**
 * @brief Loads, caches and owns VideoPlayer objects by file path.
 */
class VideoCenter
{
public:
	static VideoCenter *get_instance() {
		static VideoCenter VC;
		return &VC;
	}
	~VideoCenter();

	VideoPlayer *get(const std::string &path);
	VideoPlayer *get(const char *path) { return get(std::string{path}); }
	VideoPlayer *play(
		const std::string &path,
		ALLEGRO_MIXER *mixer,
		bool loop = false);
	void update();
	bool erase(const std::string &path);
	void clear();

private:
	VideoCenter() {}
	std::map<std::string, VideoPlayer*> videos;
};

#endif
