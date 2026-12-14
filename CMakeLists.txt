cmake_minimum_required(VERSION 3.18)
project(WarbladeApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# SFML is linked statically, so the game is a single executable next to its assets.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries")

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.2
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(SFML)

# Layout used both in the build tree and in the release package (Windows, Linux):
#   bin/WarbladeApp
#   Textures/ Sounds/ Fonts/
# On macOS the game is a Warblade.app bundle with the assets in Contents/Resources.
set(WARBLADE_ASSETS Textures Sounds Fonts)
if(NOT APPLE)
    file(COPY ${WARBLADE_ASSETS} DESTINATION ${CMAKE_BINARY_DIR})
    install(DIRECTORY ${WARBLADE_ASSETS} DESTINATION . COMPONENT game)
endif()

add_subdirectory(src)

install(FILES README.md LICENSE DESTINATION . COMPONENT game)
