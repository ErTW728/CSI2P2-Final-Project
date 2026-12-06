#include "FontCenter.h"
#include <allegro5/allegro_ttf.h>
#include <algorithm>
#include <cmath>

// fixed settings
namespace FontSetting {
	const char caviar_dreams_font_path[] = "./assets/font/Caviar_Dreams_Bold.ttf";
	const char courier_new_font_path[] = "./assets/font/courbd.ttf";
	const char cascadia_mono_font_path[] = "./assets/font/CascadiaMono.ttf";
}

void
FontCenter::init() {
	for(const int &fs : FontSize::list) {
		caviar_dreams[fs] = al_load_ttf_font(FontSetting::caviar_dreams_font_path, fs, 0);
		courier_new[fs] = al_load_ttf_font(FontSetting::courier_new_font_path, fs, 0);
		cascadia_mono[fs] = al_load_ttf_font(FontSetting::cascadia_mono_font_path, fs, 0);
		font_sources[caviar_dreams[fs]] = {
			FontSetting::caviar_dreams_font_path, fs};
		font_sources[courier_new[fs]] = {
			FontSetting::courier_new_font_path, fs};
		font_sources[cascadia_mono[fs]] = {
			FontSetting::cascadia_mono_font_path, fs};
	}
}

ALLEGRO_FONT *
FontCenter::get_scaled_font(ALLEGRO_FONT *base_font, double scale) {
	if(!base_font || scale <= 0.0) return base_font;
	const auto source = font_sources.find(base_font);
	if(source == font_sources.end()) return base_font;

	const int target_size = std::max(1, static_cast<int>(std::round(
		source->second.second * scale)));
	if(target_size == source->second.second) return base_font;

	const auto key = std::make_pair(source->second.first, target_size);
	const auto existing = scaled_fonts.find(key);
	if(existing != scaled_fonts.end()) return existing->second;

	ALLEGRO_FONT *scaled = al_load_ttf_font(
		source->second.first.c_str(), target_size, 0);
	if(!scaled) return base_font;
	scaled_fonts[key] = scaled;
	return scaled;
}

FontCenter::~FontCenter() {
	for(auto &[key, font] : scaled_fonts)
		al_destroy_font(font);
	for(auto &[size, font] : caviar_dreams)
		al_destroy_font(font);
	for(auto &[size, font] : courier_new)
		al_destroy_font(font);
	for(auto &[size, font] : cascadia_mono)
		al_destroy_font(font);
}
