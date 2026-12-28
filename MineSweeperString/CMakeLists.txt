

cmake_minimum_required(VERSION 3.21)

project(MineSweeperString LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(unofficial-pdcurses CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)


add_executable(MineSweeperString
    resource.rc
    src_minesweeperstring/main.c
    src_minesweeperstring/main.h
    src_minesweeperstring/init_sdl.h 
    src_minesweeperstring/game.h 
    src_minesweeperstring/init_sdl.c 
    src_minesweeperstring/game.c
    src_minesweeperstring/border.c
    src_minesweeperstring/border.h 
    src_minesweeperstring/load_media.h 
    src_minesweeperstring/load_media.c 
    src_minesweeperstring/board.h 
    src_minesweeperstring/board.c  
    src_minesweeperstring/mines.c 
    src_minesweeperstring/mines.h 
    src_minesweeperstring/clock.c 
    src_minesweeperstring/clock.h 
    src_minesweeperstring/face.h 
    src_minesweeperstring/face.c)

set_property(TARGET MineSweeperString PROPERTY CXX_STANDARD 20)


target_link_libraries(MineSweeperString
    PRIVATE
        unofficial::pdcurses::pdcurses
        SDL3::SDL3
        SDL3_image::SDL3_image
)


add_custom_command(TARGET MineSweeperString POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:MineSweeperString>
        $<TARGET_FILE_DIR:MineSweeperString>
    COMMAND_EXPAND_LISTS
)
