cmake_minimum_required(VERSION 3.18)

file(GLOB CLASSES *.cpp)

set(SOURCES ${CLASSES})

add_executable(WarbladeApp
    ${SOURCES}
)

target_link_libraries(WarbladeApp PRIVATE
    sfml-graphics
    sfml-audio
    sfml-network
    sfml-window
    sfml-system
)