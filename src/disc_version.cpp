// Running from the Europe disc as well (see disc_version.h).
//
// The loader hands over each title's program once it's unpacked, before it reads the entry point,
// the imports or anything else (XexModule::SetImageFilter, patches/rexglue-sdk.patch). A Europe
// program is turned into the USA one with the steps in generated/native/europe_patch.cpp, made by
// tools/native/make_europe_patch.py, which also describes the format. The result has to be the USA
// program to the last byte, or it isn't used. Nothing on the player's disk is changed.

#include "disc_version.h"

#include <rex/logging.h>
#include <rex/system.h>
#include <rex/system/xex_module.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#if defined(SVR_NATIVE_RENDERER)
#include <miniz.h>
#endif

#if defined(SVR_EUROPE_PATCH)
extern const uint32_t g_europe_program_crc;
extern const uint32_t g_usa_program_crc;
extern const size_t g_europe_patch_unpacked;
extern const size_t g_europe_patch_size;
extern const uint8_t g_europe_patch[];
#endif

namespace svr {
namespace {

constexpr uint32_t kUsaEntryPoint = 0x821C1830;  // where the recompiled program starts

bool g_europe = false;

uint32_t Be32(const uint8_t* p) {
  return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}

uint32_t EntryPoint(const std::vector<uint8_t>& headers) {
  if (headers.size() < 24)
    return 0;
  const uint32_t count = Be32(&headers[20]);
  for (uint32_t i = 0; i < count && 32 + i * 8 <= headers.size(); ++i) {
    if (Be32(&headers[24 + i * 8]) == 0x00010100)  // XEX_HEADER_ENTRY_POINT
      return Be32(&headers[28 + i * 8]);
  }
  return 0;
}

// Developer tool, for make_europe_patch.py: writes the program as the loader unpacked it.
void DumpProgramIfRequested(const std::vector<uint8_t>& headers, const uint8_t* image,
                            uint32_t image_size) {
  const char* path = std::getenv("SVR_DUMP_PROGRAM");
  if (!path || !*path)
    return;
  if (FILE* file = std::fopen(path, "wb")) {
    const uint32_t size = uint32_t(headers.size());
    std::fwrite(&size, 4, 1, file);
    std::fwrite(headers.data(), 1, size, file);
    std::fwrite(image, 1, image_size, file);
    std::fclose(file);
    REXLOG_INFO("SVR_DUMP_PROGRAM: wrote {}", path);
  }
}

#if defined(SVR_EUROPE_PATCH) && defined(SVR_NATIVE_RENDERER)
constexpr uint32_t kHeaderRoom = 0x10000;  // the headers' place before the image

uint32_t Crc(const std::vector<uint8_t>& program) {
  return uint32_t(mz_crc32(MZ_CRC32_INIT, program.data(), program.size()));
}

// Applies the patch to `from` (headers, padding, image). Empty when it doesn't fit.
std::vector<uint8_t> ApplyEuropePatch(const std::vector<uint8_t>& from) {
  std::vector<uint32_t> patch((g_europe_patch_unpacked + 3) / 4);
  mz_ulong unpacked = mz_ulong(g_europe_patch_unpacked);
  if (mz_uncompress(reinterpret_cast<uint8_t*>(patch.data()), &unpacked, g_europe_patch,
                    mz_ulong(g_europe_patch_size)) != MZ_OK ||
      unpacked != g_europe_patch_unpacked)
    return {};
  const size_t words = from.size() / 4;
  const uint32_t steps = patch[0], fresh_words = patch[1] / 4;
  const uint32_t* source = &patch[2];
  const uint32_t* count = source + steps;
  const uint32_t* fresh = count + steps;
  const uint32_t changes = fresh[steps];
  const uint32_t* skip = fresh + steps + 1;
  const uint32_t* add = skip + changes;
  const uint32_t* bytes = add + changes;
  if (size_t(bytes - patch.data()) + fresh_words != patch.size())
    return {};

  std::vector<uint8_t> to(from.size());
  size_t at = 0, taken = 0;
  for (uint32_t i = 0; i < steps; ++i) {
    if (source[i] + size_t(count[i]) > words || at + count[i] + fresh[i] > words ||
        taken + fresh[i] > fresh_words)
      return {};
    std::memcpy(&to[at * 4], &from[size_t(source[i]) * 4], size_t(count[i]) * 4);
    at += count[i];
    if (fresh[i])
      std::memcpy(&to[at * 4], bytes + taken, size_t(fresh[i]) * 4);
    at += fresh[i];
    taken += fresh[i];
  }
  if (at != words)
    return {};
  size_t word = 0;
  for (uint32_t i = 0; i < changes; ++i, ++word) {
    word += skip[i];
    if (word >= words)
      return {};
    uint8_t* p = &to[word * 4];
    const uint32_t v = Be32(p) + add[i];
    p[0] = uint8_t(v >> 24), p[1] = uint8_t(v >> 16), p[2] = uint8_t(v >> 8), p[3] = uint8_t(v);
  }
  return to;
}

bool EuropeToUsa(std::vector<uint8_t>& headers, uint8_t* image, uint32_t image_size) {
  if (headers.size() > kHeaderRoom)
    return false;
  std::vector<uint8_t> program(size_t(kHeaderRoom) + image_size);
  std::memcpy(program.data(), headers.data(), headers.size());
  std::memcpy(program.data() + kHeaderRoom, image, image_size);
  if (const uint32_t crc = Crc(program); crc != g_europe_program_crc) {
    REXLOG_WARN("Disc: not the known Europe program ({:08X})", crc);
    return false;
  }
  program = ApplyEuropePatch(program);
  if (program.empty() || Crc(program) != g_usa_program_crc) {
    REXLOG_ERROR("Disc: the Europe program didn't become the USA one");
    return false;
  }
  headers.assign(program.begin(), program.begin() + Be32(&program[8]));
  std::memcpy(image, program.data() + kHeaderRoom, image_size);
  return true;
}
#else
bool EuropeToUsa(std::vector<uint8_t>&, uint8_t*, uint32_t) { return false; }
#endif

bool FilterProgram(std::vector<uint8_t>& headers, uint8_t* image, uint32_t image_size) {
  DumpProgramIfRequested(headers, image, image_size);
  const uint32_t entry = EntryPoint(headers);
  if (entry == kUsaEntryPoint) {
    REXLOG_INFO("Disc: USA version");
    return true;
  }
  if (EuropeToUsa(headers, image, image_size)) {
    g_europe = true;
    REXLOG_INFO("Disc: Europe version, arranged like the USA one");
    return true;
  }
  // Any other program would stop at its first instruction, without a word to the player.
  REXLOG_ERROR("Disc: this version of the game isn't supported (program starts at {:08X})", entry);
  rex::FlushLogging();
  rex::ShowSimpleMessageBox(
      rex::SimpleMessageBoxType::Error,
      "This isn't a version of WWE Legends of WrestleMania the port knows.\n\n"
      "It runs the USA and the Europe disc of the Xbox 360 game. Check that your disc image is one "
      "of those, complete and unchanged.");
  std::_Exit(1);
}

}  // namespace

bool IsEuropeDisc() { return g_europe; }

void InstallDiscVersions() { rex::runtime::XexModule::SetImageFilter(&FilterProgram); }

}  // namespace svr
