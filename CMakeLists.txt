# legends - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
# The release version (shown in the in-game settings menu; package_release.ps1 uses it too).
project(legends VERSION 0.1.5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(LEGENDS_SOURCES
    src/main.cpp
    src/fps_hooks.cpp
    src/cutaway_camera.cpp
    src/gpu_wait.cpp
    src/movie_loader.cpp
    src/game_locator.cpp
    src/disc_version.cpp
    src/language.cpp
    src/input_script.cpp
    src/timer_resolution.cpp
    src/loading_hooks.cpp
    src/widescreen.cpp
    src/unlock_all.cpp
    src/mods.cpp
    src/import_2009.cpp
    src/pad_icons.cpp
    src/key_glyphs.cpp
    src/skip_intros.cpp
    src/text_entry.cpp
    src/vibration_setting.cpp
    src/updater.cpp
)

if(WIN32)
    add_executable(legends WIN32 ${LEGENDS_SOURCES})
else()
    add_executable(legends ${LEGENDS_SOURCES})
endif()

rexglue_setup_target(legends GPU_PLUGINS xenos)
target_compile_definitions(legends PRIVATE SVR_VERSION="${PROJECT_VERSION}")
if(WIN32)
    # Game file picker (src/game_locator.cpp).
    target_link_libraries(legends PRIVATE comdlg32)
    # 1 ms timer resolution (src/timer_resolution.cpp).
    target_link_libraries(legends PRIVATE winmm)
    # Update check and download (src/updater.cpp).
    target_link_libraries(legends PRIVATE winhttp)
endif()
# The updater reads GitHub's release info with nlohmann/json and unpacks the release zip with
# stb_image's zlib decoder, both header-only and already in the SDK's third-party tree.
target_include_directories(legends PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rexglue-sdk/thirdparty/inja/third_party/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rexglue-sdk/thirdparty/stb
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rexglue-sdk/thirdparty/imgui)

# Developer call census of the D3D library functions, for native
# renderer reverse engineering. Off by default; never ship a build with it on.
option(SVR_D3D_CENSUS "Count calls to the game's D3D library functions" OFF)
# Native renderer (cmake/native_renderer.cmake). Its hooks override the
# same D3D functions the census wraps, so the two are exclusive.
option(SVR_NATIVE_RENDERER "Draw through plume instead of emulating the Xenos GPU" OFF)
if(SVR_NATIVE_RENDERER AND SVR_D3D_CENSUS)
    message(FATAL_ERROR "SVR_NATIVE_RENDERER and SVR_D3D_CENSUS hook the same functions; pick one")
endif()
# Shader dump only (SVR_DUMP_SHADERS=<dir>), on the emulated GPU: the shaders for
# generated/native/shader_cache.cpp.
option(SVR_SHADER_DUMP "Dump every shader the game creates (SVR_DUMP_SHADERS)" OFF)
if(SVR_D3D_CENSUS)
    target_sources(legends PRIVATE src/dev/d3d_census.cpp src/dev/shader_dump.cpp)
elseif(SVR_SHADER_DUMP)
    target_sources(legends PRIVATE src/dev/shader_dump.cpp)
endif()
if(SVR_NATIVE_RENDERER)
    include(cmake/native_renderer.cmake)
    svr_add_native_renderer(legends)
    # The Europe disc: what turns its program into the recompiled USA one (src/disc_version.cpp,
    # tools/native/make_europe_patch.py). Without it, the build runs the USA disc only.
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/native/europe_patch.cpp")
        target_sources(legends PRIVATE generated/native/europe_patch.cpp)
        target_compile_definitions(legends PRIVATE SVR_EUROPE_PATCH=1)
    endif()
endif()

# Overlay fonts (Press Start 2P for the FPS counter, SIL OFL 1.1) next to the executable.
add_custom_command(TARGET legends POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/res/fonts" "$<TARGET_FILE_DIR:legends>/fonts")
