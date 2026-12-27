// Steady camera in the entrance cutaways at 60 fps.
//
// While a wrestler makes their entrance, the game sometimes cuts to the opponent waiting in the ring.
// That cutaway has its own camera track, and the game restarts the track in every frame it draws:
// sub_823AF370 starts it from time 0 and then moves it to the present time. Camera keys are stored
// for 30 fps, one for every second tick (1/60 s), and the key reader (sub_82213BB8) only reads one
// on an even tick. At the 30 fps the entrances were made for, each frame falls on an even tick. At
// 60 fps every other frame falls between two keys, reads none, and so shows the track's very first
// position; the frames in between get halfway from there to the right one. The camera jumps between
// the two 60 times a second, which looks like violent shaking.
//
// So when the track is moved like that, the key before the present time is read first and the
// camera placed on it. The reader then goes on from there, as it does in a track that just plays.

#include "generated/default/legends_init.h"

#include <cstdint>

#include <rex/hook.h>

namespace {

// The frame rate settings: +60 is how many ticks a frame lasts, 1.0 at 60 fps.
constexpr uint32_t kTicksPerFrame = 0x82B50D08 + 60;

// The entrance camera (its constructor is sub_82213A68).
constexpr uint32_t kTime = 272;          // in ticks
constexpr uint32_t kFov = 240;           // now; the key's is at +244
constexpr uint32_t kKeyFov = 244;
constexpr uint32_t kKeyFormat = 1144;    // 1: the keys hold a field of view too
constexpr uint32_t kOtherTrack = 1152;   // object with another kind of track, in use if +28 is set
// Its move from one key to the next (sub_82211CB8 sets it up, sub_82213638 steps it).
constexpr uint32_t kPosition = 464;      // now; 16 bytes
constexpr uint32_t kKeyPosition = 496;
constexpr uint32_t kMoveLength = 560;    // in ticks
constexpr uint32_t kMoveDone = 564;
constexpr uint32_t kRotation = 576;      // now; three rows of 16 bytes, then the position again
constexpr uint32_t kKeyRotation = 640;

thread_local bool g_moving_track = false;  // inside sub_823AF370
thread_local float g_next_time = 0.0f;     // where the track is if it just plays on

float LoadFloat(uint8_t* base, uint32_t va) {
  PPCRegister r;
  r.u32 = REX_LOAD_U32(va);
  return r.f32;
}

void StoreFloat(uint8_t* base, uint32_t va, float value) {
  PPCRegister r;
  r.f32 = value;
  REX_STORE_U32(va, r.u32);
}

void Copy(uint8_t* base, uint32_t to, uint32_t from, uint32_t bytes) {
  for (uint32_t i = 0; i < bytes; i += 4) REX_STORE_U32(to + i, REX_LOAD_U32(from + i));
}

// Places the camera on the last key before tick `now`.
void PlaceOnKeyBefore(PPCContext& ctx, uint8_t* base, uint32_t camera, int now) {
  const PPCContext saved = ctx;
  StoreFloat(base, camera + kTime, float((now - 1) & ~1));
  ctx.r4.u64 = 0;  // leave the key's commands (sounds, cuts) alone
  __imp__sub_82213BB8(ctx, base);
  const bool read = ctx.r3.s32 == 1;
  const auto rounding = ctx.fpscr;  // goes with the processor's own setting, so it stays
  ctx = saved;
  ctx.fpscr = rounding;
  StoreFloat(base, camera + kTime, float(now));
  if (!read) return;

  Copy(base, camera + kPosition, camera + kKeyPosition, 16);
  Copy(base, camera + kRotation, camera + kKeyRotation, 48);
  Copy(base, camera + kRotation + 48, camera + kKeyPosition, 16);
  StoreFloat(base, camera + kMoveDone, LoadFloat(base, camera + kMoveLength));
  if (REX_LOAD_U32(camera + kKeyFormat) == 1) Copy(base, camera + kFov, camera + kKeyFov, 4);
}

}  // namespace

REX_HOOK_RAW(sub_823AF370) {
  g_moving_track = true;
  g_next_time = 0.0f;
  __imp__sub_823AF370(ctx, base);
  g_moving_track = false;
}

REX_HOOK_RAW(sub_82213BB8) {
  const uint32_t camera = ctx.r3.u32;
  if (!g_moving_track) {
    __imp__sub_82213BB8(ctx, base);
    return;
  }
  const float time = LoadFloat(base, camera + kTime);
  const uint32_t other = REX_LOAD_U32(camera + kOtherTrack);
  if (time >= 2.0f && time != g_next_time && LoadFloat(base, kTicksPerFrame) == 1.0f &&
      !(other && REX_LOAD_U32(other + 28))) {
    PlaceOnKeyBefore(ctx, base, camera, int(time));
  }
  __imp__sub_82213BB8(ctx, base);
  g_next_time = LoadFloat(base, camera + kTime);
}
