// The game's region, and the languages it offers.
//
// The two discs' programs do one thing differently: the object that says where the game is sold
// (made by sub_821BDAE8) has region 0 in the USA one and 3 in the Europe one. The legal screen and
// the list of languages depend on it. The Europe disc runs the USA program here (disc_version.h),
// so it gets its own region back.
//
// The list (sub_821BD9D8: r3 = that object, r4 = the list, r6 = its length) is English and French
// for region 0, and English, French, Italian, German and Spanish for region 3. A language that isn't
// in it falls back to English. Both discs have the text of all five, so both offer Europe's list.

#include "disc_version.h"

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/types.h>

#include <cstdint>

#include "reblue/core/memory_helpers.h"

namespace {
constexpr uint32_t kRegion = 4;  // in the object
constexpr uint32_t kUsa = 0, kEurope = 3;
}  // namespace

REX_EXTERN(__imp__sub_821BDAE8);
REX_HOOK_RAW(sub_821BDAE8) {
  __imp__sub_821BDAE8(ctx, base);
  if (ctx.r3.u32 && svr::IsEuropeDisc()) {
    bd::mem::store<uint32_t>(ctx.r3.u32 + kRegion, kEurope);
    REXLOG_INFO("Disc: region set to Europe");
  }
}

REX_EXTERN(__imp__sub_821BD9D8);
REX_HOOK_RAW(sub_821BD9D8) {
  const uint32_t region = ctx.r3.u32 + kRegion;
  const bool usa = bd::mem::load<uint32_t>(region) == kUsa;
  if (usa)
    bd::mem::store<uint32_t>(region, kEurope);
  __imp__sub_821BD9D8(ctx, base);
  if (usa)
    bd::mem::store<uint32_t>(region, kUsa);
}
