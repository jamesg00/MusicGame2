cmake_minimum_required(VERSION 3.24)
project(RhythmSDL3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# If you have prebuilt SDL packages, set SDL_ROOT to the folder that contains
# x86_64-w64-mingw32 (or i686-w64-mingw32) with include/ and lib/ inside.
set(SDL_ROOT "" CACHE PATH "Path to SDL3 prebuilt root")

# Prefer local SDL source if you dropped it into the repo (e.g., ./SDL or ./SDL3)
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/SDL/CMakeLists.txt")
    add_subdirectory(SDL)
    set(SDL3_LIB SDL3::SDL3)
elseif (EXISTS "${CMAKE_CURRENT_LIST_DIR}/SDL3/CMakeLists.txt")
    add_subdirectory(SDL3)
    set(SDL3_LIB SDL3::SDL3)
else()
    if (SDL_ROOT)
        list(APPEND CMAKE_PREFIX_PATH "${SDL_ROOT}/x86_64-w64-mingw32")
    endif()
    find_package(SDL3 REQUIRED)
    set(SDL3_LIB SDL3::SDL3)
endif()

find_package(SDL3_image REQUIRED)
find_package(SDL3_ttf REQUIRED)

include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

add_executable(RhythmSDL3 ${SOURCES})

target_include_directories(RhythmSDL3 PRIVATE src)

target_link_libraries(RhythmSDL3 PRIVATE
    ${SDL3_LIB}
    SDL3_image::SDL3_image
    SDL3_ttf::SDL3_ttf
    nlohmann_json::nlohmann_json
)
