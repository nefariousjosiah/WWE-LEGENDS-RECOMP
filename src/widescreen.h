// Wide and tall screens (settings menu > Screen shape: Auto, 16:10, 21:9, 32:9). See widescreen.cpp.
#pragma once

#include <cstdint>

namespace svr {

// The window's size in pixels, given once a frame: the Auto shape follows it.
void WindowSize(uint32_t width, uint32_t height);

// The screen shape picked in the settings menu as a width / height ratio (Auto: the window's), or
// 0 for the game's own 16:9 (and for "stretch to fill").
double WideAspect();

// How much wider (Wide) or taller (Tall) than 16:9 the game is drawn: 1 when it isn't.
float WideFactor();
float TallFactor();

}  // namespace svr
