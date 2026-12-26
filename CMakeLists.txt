

cmake_minimum_required(VERSION 3.21)

project(StringGraphicRogue LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(unofficial-pdcurses CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)


add_executable(StringGraphicRogue
    src_minesweeperstring/main.c
    src_minesweeperstring/main.h
    src_minesweeperstring/init_sdl.h 
    src_minesweeperstring/game.h 
    src_minesweeperstring/init_sdl.c 
    src_minesweeperstring/game.c
)

set_property(TARGET StringGraphicRogue PROPERTY CXX_STANDARD 20)


target_link_libraries(StringGraphicRogue
    PRIVATE
        unofficial::pdcurses::pdcurses
        SDL3::SDL3
        SDL3_image::SDL3_image
)


add_custom_command(TARGET StringGraphicRogue POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:test>
        $<TARGET_FILE_DIR:test>
    COMMAND_EXPAND_LISTS
)
