cmake_minimum_required(VERSION 3.16)
project(MayorsOffice LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Point CMake directly to our bundled SFML 3.1.0 installation (built with matching GCC)
list(PREPEND CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/third_party/sfml-3.1.0")
set(SFML_STATIC_LIBRARIES TRUE)
find_package(SFML 3.1 COMPONENTS Graphics Window System Audio REQUIRED)

# Compile sqlite3.c amalgamation without C++ warning noise, while enforcing -Wall -Wextra on our C++ code
if(MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:/W4>)
else()
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Wall> $<$<COMPILE_LANGUAGE:CXX>:-Wextra>)
endif()

set(CORE_SRC
    third_party/sqlite3.c
    src/CityState.cpp
    src/DatabaseManager.cpp)

add_executable(MayorsOffice
    ${CORE_SRC}
    src/main.cpp
    src/Game.cpp
    src/AssetManager.cpp
    src/AudioManager.cpp
    src/UIWidgets.cpp)

target_include_directories(MayorsOffice PRIVATE include third_party)
target_link_libraries(MayorsOffice PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_custom_command(TARGET MayorsOffice POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:MayorsOffice>/assets)

# Window-free tools: seed validator and balance simulator (Spec v2 Section 8)
add_executable(SeedCheck ${CORE_SRC} tests/seed_check.cpp)
add_executable(SimBot    ${CORE_SRC} tests/sim_bot.cpp)

foreach(t SeedCheck SimBot)
    target_include_directories(${t} PRIVATE include third_party)
    add_custom_command(TARGET ${t} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${t}>/assets)
endforeach()

if(UNIX AND NOT APPLE)
    foreach(t MayorsOffice SeedCheck SimBot)
        target_link_libraries(${t} PRIVATE dl pthread)
    endforeach()
endif()
