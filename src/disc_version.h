// The game's two releases. The port is recompiled from the USA disc's program (default.xex). The
// Europe disc has the same files, but its program was compiled again two days later, which moved
// functions, texts and tables to other addresses: the recompiled code can't use it as it is. So it's
// rearranged into the USA program in memory while it loads (disc_version.cpp), and everything after
// that is the same for both discs, but for the region (language.cpp).

#pragma once

namespace svr {

// Before the game's program is loaded.
void InstallDiscVersions();

// The game is running from the Europe disc (known once its program is loaded).
bool IsEuropeDisc();

}  // namespace svr
