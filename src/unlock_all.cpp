// Unlock everything (settings menu > Unlock everything, cvar svr_unlock_all).
//
// What is unlocked (match types, arenas, second costumes and the rest) is 22 bytes in the profile
// (profile +0x17EE4), one per item. sub_8243B4C0 answers whether item N is unlocked, and
// sub_8243B780 does it for the three superstars that have to be earned (items 0-2). Unlocking an
// item (sub_8243B520) only sets its byte when the item's entry in the reward data (*0x82B5A738,
// then two bytes per item, +0 non-zero) says it can be unlocked.
//
// With the setting on, both answer "unlocked"; the hooks write nothing to the profile. But the
// game's reward code only unlocks an item when the check says it is locked, so rewards earned with
// the setting on aren't recorded (the settings menu warns about it).
//
// Item 21 isn't a reward: it says SvR 2009's superstars have been imported. The import skips its
// work when it is set, and the lists that go on after the legends count on those superstars being
// there. So the setting leaves it alone.

#include <rex/cvar.h>
#include <rex/ppc.h>
#include <rex/runtime.h>
#include <rex/system/xmemory.h>

#include <cstdint>

REXCVAR_DEFINE_BOOL(svr_unlock_all, false, "SvR",
                    "Every superstar, arena, attire and other reward is available; the save itself "
                    "is not changed");

namespace {
constexpr uint32_t kRewards = 0x82B5A738;
constexpr uint32_t kItemCount = 22;  // sub_8243B4C0 and the loop in sub_8243B5A0 stop here
constexpr uint32_t kImported2009 = 21;

const uint8_t* Guest(uint32_t va) {
  auto* rt = rex::Runtime::instance();
  return rt && rt->memory() && va ? rt->memory()->TranslateVirtual<const uint8_t*>(va) : nullptr;
}

uint32_t GuestU32(uint32_t va) {
  const uint8_t* p = Guest(va);
  return p ? (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3] : 0;
}

bool CanUnlock(uint32_t item) {
  if (item >= kItemCount || item == kImported2009) {
    return false;
  }
  const uint32_t rewards = GuestU32(kRewards);
  const uint32_t entries = rewards ? GuestU32(rewards) : 0;
  const uint8_t* entry = entries ? Guest(entries + item * 2) : nullptr;
  return entry && entry[0] != 0;
}
}  // namespace

// sub_8243B4C0 just read item N's byte (r3; r31 = the item).
void SvrUnlockAllHook(PPCRegister& r3, PPCRegister& r31) {
  if (REXCVAR_GET(svr_unlock_all) && r3.u32 == 0 && CanUnlock(r31.u32)) {
    r3.u64 = 1;
  }
}

// The three superstars (sub_8243B780): true jumps to where it answers "available".
bool SvrUnlockAllOn() {
  return REXCVAR_GET(svr_unlock_all);
}
