// Main menu > Import SmackDown vs. Raw 2009.
//
// The game unlocks SvR 2009's superstars, and copies created superstars over, from a SvR 2009 save.
// It opens "SaveData.dat" of title 54510826 (SvR 2009), which its default.xex names as an alternate
// title; on the console all games' saves are in one place. Here each game has its own userdata
// folder, so a copy of that save is put in this game's, under SvR 2009's title:
// - from the SvR 2009 port (svr2009.exe) in a folder next to this game's, and
// - from the folder "svr2009 save" next to the executable: a SvR 2009 port's userdata folder, or a
//   save file from an Xbox 360 (a CON package), however deep in it.
// The newest one is used, and copied again when it has changed. The source is only ever read.

#include "import_2009.h"

#include "mods.h"

#include <rex/logging.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xam/content_device.h>
#include <rex/system/xam/content_manager.h>
#include <rex/system/xam/user_profile.h>

#include <fmt/format.h>

#include <algorithm>
#include <cctype>
#include <optional>
#include <string>
#include <system_error>
#include <vector>

namespace svr {
namespace fs = std::filesystem;

namespace {

constexpr const char* kSaveName = "SaveData.dat";       // the save's name, a folder here
constexpr const char* kTitle2009 = "54510826";
constexpr uint32_t kTitleId2009 = 0x54510826;

struct Source {
  fs::path path;      // a folder with the save's files, or a package
  bool package = false;
  fs::file_time_type time{};
};

std::string U8(const fs::path& p) {
  const std::u8string s = p.u8string();
  return std::string(s.begin(), s.end());
}

bool SameName(const fs::path& p, std::string_view name) {
  const std::string s = U8(p.filename());
  return s.size() == name.size() &&
         std::equal(s.begin(), s.end(), name.begin(), [](unsigned char a, unsigned char b) {
           return std::tolower(a) == std::tolower(b);
         });
}

// The newest file in a save folder; none if the folder has no files.
std::optional<fs::file_time_type> NewestFile(const fs::path& dir) {
  std::error_code ec;
  std::optional<fs::file_time_type> newest;
  for (const auto& file : fs::directory_iterator(dir, ec)) {
    std::error_code e;
    if (!file.is_regular_file(e) || file.file_size(e) == 0 || e)
      continue;
    const auto time = file.last_write_time(e);
    if (!e && (!newest || time > *newest))
      newest = time;
  }
  return newest;
}

// A SvR 2009 port's userdata folder: <profile>\54510826\00000001\SaveData.dat.
void AddUserData(const fs::path& user_data, std::vector<Source>& found) {
  std::error_code ec;
  for (const auto& profile : fs::directory_iterator(user_data, ec)) {
    const fs::path save = profile.path() / kTitle2009 / "00000001" / kSaveName;
    std::error_code e;
    if (!fs::is_directory(save, e))
      continue;
    if (const auto time = NewestFile(save))
      found.push_back({save, false, *time});
  }
}

// The player's own folder: any save in it, whatever it was copied from.
void AddDropped(const fs::path& dir, std::vector<Source>& found) {
  std::error_code ec;
  auto it = fs::recursive_directory_iterator(
      dir, fs::directory_options::skip_permission_denied, ec);
  for (; !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
    if (it.depth() > 8) {
      it.disable_recursion_pending();
      continue;
    }
    std::error_code e;
    if (it->is_directory(e)) {
      if (SameName(it->path(), kSaveName))
        if (const auto time = NewestFile(it->path())) {
          found.push_back({it->path(), false, *time});
          it.disable_recursion_pending();
        }
      continue;
    }
    uint32_t title = 0;
    if (it->is_regular_file(e) &&
        PackageType(it->path(), &title) == uint32_t(rex::system::XContentType::kSavedGame) &&
        title == kTitleId2009)
      found.push_back({it->path(), true, it->last_write_time(e)});
  }
}

bool CopyFiles(const Source& source, const fs::path& dest, std::string& error) {
  if (source.package)
    return CopySavePackage(source.path, dest, error);
  std::error_code ec;
  fs::create_directories(dest, ec);
  for (const auto& file : fs::directory_iterator(source.path, ec)) {
    std::error_code e;
    if (!file.is_regular_file(e))
      continue;
    const fs::path to = dest / file.path().filename();
    if (!fs::copy_file(file.path(), to, fs::copy_options::overwrite_existing, e) || e ||
        fs::file_size(to, e) != file.file_size(e) || e) {
      error = "copying " + U8(file.path().filename()) + " failed";
      return false;
    }
  }
  if (ec)
    error = "couldn't read the save's folder";
  return !ec;
}

}  // namespace

void Import2009Save(rex::system::KernelState* kernel, const fs::path& game_dir,
                    const fs::path& user_data) {
  auto* content = kernel ? kernel->content_manager() : nullptr;
  if (!content || !kernel->user_profile())
    return;

  std::vector<Source> found;
  std::error_code ec;
  for (const auto& folder : fs::directory_iterator(game_dir.parent_path(), ec)) {
    std::error_code e;
    if (folder.is_directory(e) && fs::exists(folder.path() / "svr2009.exe", e))
      AddUserData(folder.path() / "userdata", found);
  }
  AddDropped(game_dir / kImport2009Folder, found);
  if (found.empty())
    return;
  const Source& source = *std::max_element(
      found.begin(), found.end(), [](const Source& a, const Source& b) { return a.time < b.time; });

  const uint64_t xuid = kernel->user_profile()->xuid();
  const fs::path saves = user_data / fmt::format("{:016X}", xuid) /
                         kTitle2009 / "00000001";
  const fs::path dest = saves / kSaveName;
  // The copy's files are given the source's time: the same one isn't copied again.
  if (const auto time = NewestFile(dest); time && *time == source.time)
    return;

  // Beside it first, so a copy that fails leaves the last good one in place. Only this copy is ever
  // replaced: the game's own save is under its own title.
  const fs::path fresh = saves / "SaveData.dat.new";
  fs::remove_all(fresh, ec);
  std::string error;
  if (!CopyFiles(source, fresh, error) || !NewestFile(fresh)) {
    REXLOG_WARN("Import: couldn't copy the SvR 2009 save {}: {}", U8(source.path),
                error.empty() ? "it has no files" : error);
    fs::remove_all(fresh, ec);
    return;
  }
  for (const auto& file : fs::directory_iterator(fresh, ec)) {
    std::error_code e;
    fs::last_write_time(file.path(), source.time, e);
  }
  fs::remove_all(dest, ec);
  fs::rename(fresh, dest, ec);
  if (ec) {
    REXLOG_WARN("Import: couldn't put the SvR 2009 save in place: {}", ec.message());
    return;
  }
  rex::system::xam::XCONTENT_AGGREGATE_DATA data;
  data.device_id = uint32_t(rex::system::xam::DummyDeviceId::HDD);
  data.content_type = rex::system::XContentType::kSavedGame;
  data.title_id = kTitleId2009;
  data.xuid = xuid;
  data.set_file_name(kSaveName);
  data.set_display_name(u"SmackDown vs. Raw 2009");
  content->WriteContentHeaderFile(xuid, data, 0);
  REXLOG_INFO("Import: a copy of the SvR 2009 save {} is ready for the main menu's Import",
              U8(source.path));
}

}  // namespace svr
