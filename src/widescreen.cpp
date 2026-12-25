// Wide and tall screens (settings menu > Screen shape: Auto, 16:10, 21:9, 32:9).
//
// Auto takes the shape of the window (or of the screen, in fullscreen), whatever it is, so there are
// no black bars. A new shape needs new render targets: while the window is being dragged to another
// size the old one stays, and the new one is taken once the size has been still for a moment.
//
// The whole game fills the shape. 3D (matches, entrances, cutscenes, models in menus) is framed by
// the camera itself: it is given the screen's aspect, so the game shows and culls a wider (or
// taller) view and nothing is stretched. The native renderer draws into correspondingly wider
// (taller) targets and fits the 2D made for 16:9: backgrounds, full-width bars and panels running
// off the screen's edge reach the real edges, panels, text and icons keep their size in the middle
// (svr_resources.h SvrFrameShape, gpu/hooks/draw.cpp SvrFitUpVertices).
//
// The camera: sub_82375DF8 builds every scene camera's projection with sub_823758F8(matrix,
// f1 = field of view, f2 = aspect, near, far), the aspect being 16:9 (0x82036E70) or 4:3 for the
// console's display mode. The field of view is vertical (m11 = cot(0.5 * f1), m00 = m11 / f2):
// - wider than 16:9: f2 = the screen's aspect; the vertical view stays, the sides widen;
// - narrower (16:10): f2 = the screen's aspect and the vertical view widened by as much, so the
//   width stays what 16:9 shows and the extra height shows more above and below.

#include "widescreen.h"

#include <rex/cvar.h>
#include <rex/ppc.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <string>

namespace svr {
namespace {

constexpr double kAspect16x9 = 16.0 / 9.0;
// The projection's angle scale (sub_823758F8: lfs 0x820008C8).
constexpr double kProjectionAngleScale = 0.5;

// Auto: this close to 16:9 is 16:9 (1366x768 screens), and past these the rest is bars.
constexpr double kSameShape = 0.01;
constexpr double kNarrowest = 4.0 / 3.0, kWidest = 32.0 / 9.0;
constexpr auto kSizeStill = std::chrono::milliseconds(250);

std::atomic<double> g_window_aspect{0.0};  // 0 = 16:9

}  // namespace

void WindowSize(uint32_t width, uint32_t height) {
  using Clock = std::chrono::steady_clock;
  static uint32_t s_width = 0, s_height = 0;
  static Clock::time_point s_since{};
  static bool s_taken = false;
  if (!width || !height)
    return;  // minimised
  const auto now = Clock::now();
  if (width != s_width || height != s_height) {
    const bool first = s_width == 0;
    s_width = width, s_height = height;
    s_since = now;
    s_taken = false;
    if (!first)
      return;
  } else if (s_taken || now - s_since < kSizeStill) {
    return;
  }
  s_taken = true;
  const double aspect = std::clamp(double(width) / double(height), kNarrowest, kWidest);
  g_window_aspect.store(std::fabs(aspect / kAspect16x9 - 1.0) < kSameShape ? 0.0 : aspect,
                        std::memory_order_relaxed);
}

double WideAspect() {
  // bd_aspect_ratio (gpu/settings.cpp): 2 = 16:10, 3 = 21:9, 4 = 32:9, 5 = auto; the rest draw 16:9.
  switch (std::atoi(rex::cvar::GetFlagByName("bd_aspect_ratio").c_str())) {
  case 2:
    return 16.0 / 10.0;
  case 3:
    return 64.0 / 27.0;
  case 4:
    return 32.0 / 9.0;
  case 5:
    return g_window_aspect.load(std::memory_order_relaxed);
  default:
    return 0.0;
  }
}

float WideFactor() {
  const double aspect = WideAspect();
  return aspect > kAspect16x9 ? float(aspect / kAspect16x9) : 1.0f;
}

float TallFactor() {
  const double aspect = WideAspect();
  return aspect != 0.0 && aspect < kAspect16x9 ? float(kAspect16x9 / aspect) : 1.0f;
}

}  // namespace svr

// sub_82375DF8 about to build the camera's projection (bl sub_823758F8): f1 = field of view,
// f2 = aspect.
void SvrCameraAspectHook(PPCRegister& f1, PPCRegister& f2) {
  if (std::fabs(f2.f64 - svr::kAspect16x9) > 0.01)
    return;  // the console's 4:3 display mode
  const double wide = svr::WideFactor();
  const double tall = svr::TallFactor();
  if (wide > 1.0) {
    f2.f64 = svr::kAspect16x9 * wide;
  } else if (tall > 1.0) {
    f2.f64 = svr::kAspect16x9 / tall;
    const double k = svr::kProjectionAngleScale;
    f1.f64 = std::atan(std::tan(f1.f64 * k) * tall) / k;
  }
}
