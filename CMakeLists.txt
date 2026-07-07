cmake_minimum_required(VERSION 3.18)
project(WarbladeApp)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.x
)
FetchContent_MakeAvailable(SFML)

file(COPY Textures Sounds Fonts DESTINATION ${CMAKE_BINARY_DIR})

add_subdirectory(src)