#ifndef SHARP_TEXT_REDIRECT_H_INCLUDED
#define SHARP_TEXT_REDIRECT_H_INCLUDED

#include "SharpTextRenderer.h"

// Include this only in drawing implementation files. It keeps existing draw
// call sites readable while routing text through the high-resolution overlay.
#define al_draw_text SharpTextRenderer::draw_text
#define al_draw_textf SharpTextRenderer::draw_textf

#endif
