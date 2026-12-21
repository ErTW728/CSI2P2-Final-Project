#include "VideoCenter.h"
#include "../Utils.h"
#include "../video/VideoPlayer.h"

VideoCenter::~VideoCenter() {
	clear();
}

VideoPlayer*
VideoCenter::get(const std::string &path) {
	auto it = videos.find(path);
	if(it != videos.end()) return it->second;

	VideoPlayer *player = new VideoPlayer();
	if(!player->load(path)) {
		delete player;
		GAME_ASSERT(false, "cannot find video: %s.", path.c_str());
	}
	videos[path] = player;
	return player;
}

VideoPlayer*
VideoCenter::play(
	const std::string &path,
	ALLEGRO_MIXER *mixer,
	bool loop
) {
	VideoPlayer *player = get(path);
	return player->play(mixer, loop) ? player : nullptr;
}

void
VideoCenter::update() {
	for(auto &[path, player] : videos)
		player->update();
}

bool
VideoCenter::erase(const std::string &path) {
	auto it = videos.find(path);
	if(it == videos.end()) return false;

	delete it->second;
	videos.erase(it);
	return true;
}

void
VideoCenter::clear() {
	for(auto &[path, player] : videos)
		delete player;
	videos.clear();
}
