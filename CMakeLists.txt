cmake_minimum_required(VERSION 3.16)
project(MayorsOffice LANGUAGES C CXX)

# Use C++20 cleanly (gives us simple helpers like .contains() and .starts_with() without heavy complexity)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Point CMake directly to our bundled static SFML 3.1.0 SDK (built with matching GCC)
list(PREPEND CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/third_party/sfml-3.1.0")
set(SFML_STATIC_LIBRARIES TRUE)
find_package(SFML 3.1 COMPONENTS Graphics Window System Audio REQUIRED)

# Enable strict compiler warnings on our C++ files (sqlite3.c compiles cleanly as plain C)
if(MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:/W4>)
else()
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Wall> $<$<COMPILE_LANGUAGE:CXX>:-Wextra>)
endif()

# Shared domain + database logic (zero SFML headers so automated console tests stay fast and window-free)
set(CORE_SRC
    third_party/sqlite3.c
    src/CityState.cpp
    src/DatabaseManager.cpp
    src/Endings.cpp)

# Copy assets/ next to the built .exe files once per build (avoids parallel Windows file-lock collisions)
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/assets)

# 1. Main graphical game executable
add_executable(MayorsOffice
    ${CORE_SRC}
    src/main.cpp
    src/Game.cpp
    src/GameInput.cpp
    src/GameRender.cpp
    src/GameRenderOverlays.cpp
    src/AssetManager.cpp
    src/AudioManager.cpp
    src/UIWidgets.cpp)

target_include_directories(MayorsOffice PRIVATE include third_party)
target_link_libraries(MayorsOffice PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)
add_dependencies(MayorsOffice copy_assets)

# Hide the black console window behind the GUI when launching MayorsOffice.exe on Windows (MinGW supports main() with -mwindows)
if(MINGW)
    set_target_properties(MayorsOffice PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

# 2. Window-free automated verification tools (database validator & 10,000-run balance bot)
add_executable(SeedCheck ${CORE_SRC} tests/seed_check.cpp)
add_executable(SimBot    ${CORE_SRC} tests/sim_bot.cpp)

foreach(t SeedCheck SimBot)
    target_include_directories(${t} PRIVATE include third_party)
    add_dependencies(${t} copy_assets)
endforeach()

if(UNIX AND NOT APPLE)
    foreach(t MayorsOffice SeedCheck SimBot)
        target_link_libraries(${t} PRIVATE dl pthread)
    endforeach()
endif()
