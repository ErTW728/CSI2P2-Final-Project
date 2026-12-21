#include "VideoPlayer.h"
#include <algorithm>
#include <allegro5/allegro.h>

VideoPlayer::VideoPlayer() :
	video(nullptr), started(false), paused(false), looping(false) {
}

VideoPlayer::~VideoPlayer() {
	close();
}

bool
VideoPlayer::load(const std::string &path) {
	close();
	video = al_open_video(path.c_str());
	return video != nullptr;
}

bool
VideoPlayer::play(ALLEGRO_MIXER *mixer, bool loop) {
	if(!video || !mixer) return false;

	al_start_video(video, mixer);
	started = true;
	paused = false;
	looping = loop;
	return true;
}

void
VideoPlayer::stop() {
	// A preloaded OGV has no seek mutex until al_start_video runs.
	if(video && started) {
		al_set_video_playing(video, false);
		al_seek_video(video, 0.0);
	}
	started = false;
	paused = false;
	looping = false;
}

void
VideoPlayer::update() {
	if(looping && started && !paused && !al_is_video_playing(video)) {
		al_seek_video(video, 0.0);
		al_set_video_playing(video, true);
	}
}

void
VideoPlayer::close() {
	stop();
	if(video) {
		al_close_video(video);
		video = nullptr;
	}
}

void
VideoPlayer::set_paused(bool paused) {
	if(video) {
		al_set_video_playing(video, !paused);
		this->paused = paused;
	}
}

bool
VideoPlayer::is_playing() const {
	return video && al_is_video_playing(video);
}

bool
VideoPlayer::is_finished() const {
	return started && video && !paused && !looping &&
		!al_is_video_playing(video);
}

void
VideoPlayer::draw(double x, double y, double width, double height) const {
	if(!video || width <= 0 || height <= 0) return;

	ALLEGRO_BITMAP *frame = al_get_video_frame(video);
	if(!frame) return;

	const double frame_width = al_get_bitmap_width(frame);
	const double frame_height = al_get_bitmap_height(frame);
	if(frame_width <= 0 || frame_height <= 0) return;

	// Cover the requested area while preserving the video's aspect ratio.
	const double target_ratio = width / height;
	const double frame_ratio = frame_width / frame_height;
	double source_x = 0;
	double source_y = 0;
	double source_width = frame_width;
	double source_height = frame_height;

	if(frame_ratio > target_ratio) {
		source_width = frame_height * target_ratio;
		source_x = (frame_width - source_width) / 2.0;
	} else {
		source_height = frame_width / target_ratio;
		source_y = (frame_height - source_height) / 2.0;
	}

	al_draw_scaled_bitmap(
		frame,
		source_x, source_y, source_width, source_height,
		x, y, width, height,
		0);
}
