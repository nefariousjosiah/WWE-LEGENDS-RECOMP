// Skip the intros (cvar svr_skip_intros): the game starts at the title screen.
//
// The front end of Legends of WrestleMania is the same chain of scenes as SvR 2009's, run by one
// sequencer object (made by sub_822D6780, run every frame by sub_822D67F8). The current scene's
// number is at 0x82B3E284, and a table at 0x8267FB78 has 16 bytes per scene: the function that
// creates it, the next scene when it ends with result 1, the next scene with result 0, and a
// function run on leaving it. A scene whose create function gives no scene is passed over at once
// (the table's own scene 10 has none). From launch:
//
//   0  start-up                                   sub_822E2A28
//   1  system checks                              sub_822E2738   (-> 11 instead of 3 on result 0)
//   3  legal screen                               sub_822E1F28   also queues the first packs
//   4  logos: movies\logo.bik                     sub_822E16A0
//   6  title screen, "Press START", title.bik     sub_822E1290
//   7  -> 8, what follows START (the profile and save loading) -> 9, the main menu. (7 -> 10, the
//      attract-mode demo match, when the title screen times out.)
//
//   - the legal screen (sub_822E1A48) treats its 300-frame minimum as reached. It still waits for
//     what it always waits for before it fades out: the sound system (sub_82304608) and the loader
//     queue to be empty (sub_8232FE80), so every pack it queued is in before the title screen.
//   - the logo scene isn't created (sub_822E16A0 gives no scene), so the sequencer goes straight on
//     to the title screen. The scene only plays and draws logo.bik with its sound; nothing in it is
//     needed later (the 1 -> 11 path above reaches the title screen without it too).
//
// The title screen stays: the START pressed there is the player's. The game keeps the controller
// that pressed it as player 1, and loads the profile and save from it. Loading and saves are
// untouched.

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>

#include <atomic>
#include <cstdint>

REXCVAR_DEFINE_BOOL(svr_skip_intros, false, "Game",
                    "Skip the legal screen and the logo movie at startup: the game starts at the "
                    "title screen (Press START)");

namespace {
constexpr int32_t kLegalFrames = 300;  // sub_822E1A48: cmpwi r11,300
std::atomic<bool> g_legal_logged{false};
}  // namespace

// The legal screen's shown state (sub_822E1A48) at 0x822E1A60: r11 = frames shown so far.
void SvrSkipIntrosLegalHook(PPCRegister& r11) {
  if (!REXCVAR_GET(svr_skip_intros) || r11.s32 > kLegalFrames)
    return;
  if (!g_legal_logged.exchange(true))
    REXLOG_INFO("Skip intros: legal screen shortened (frame {} of {}); it leaves once loading is done",
                r11.s32, kLegalFrames);
  r11.u64 = kLegalFrames + 1;
}

// The logo scene's create function (sub_822E16A0) entry: true returns r3 = 0, no scene.
bool SvrSkipIntrosLogoHook(PPCRegister& r3) {
  if (!REXCVAR_GET(svr_skip_intros))
    return false;
  REXLOG_INFO("Skip intros: logos (movies\\logo.bik) skipped, on to the title screen");
  r3.u64 = 0;
  return true;
}
