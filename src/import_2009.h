// Main menu > Import SmackDown vs. Raw 2009: finds a SvR 2009 save for it (import_2009.cpp).
#pragma once

#include <filesystem>

namespace rex::system {
class KernelState;
}

namespace svr {

// The folder next to the executable a player can put a SvR 2009 save in.
inline constexpr const char* kImport2009Folder = "svr2009 save";

// Copies the newest SvR 2009 save found into the saves folder in use, where the game's Import screen
// looks for it. The SvR 2009 save itself is only read. Called when the game starts.
void Import2009Save(rex::system::KernelState* kernel, const std::filesystem::path& game_dir,
                    const std::filesystem::path& user_data);

}  // namespace svr
