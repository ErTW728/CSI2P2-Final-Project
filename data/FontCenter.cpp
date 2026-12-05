#include "FontCenter.h"
#include <allegro5/allegro_ttf.h>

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
	}
}

FontCenter::~FontCenter() {
	for(auto &[size, font] : caviar_dreams)
		al_destroy_font(font);
	for(auto &[size, font] : courier_new)
		al_destroy_font(font);
	for(auto &[size, font] : cascadia_mono)
		al_destroy_font(font);
}
