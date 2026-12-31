cmake_minimum_required(VERSION 3.16)
project(15puzzle VERSION 1.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT PSP)                                   # an ordinary compiler: only the rules of the game and their test
  enable_testing()
  add_executable(engine_test tests/engine_test.cpp src/GameEngine.cpp)
  target_include_directories(engine_test PRIVATE src)
  target_compile_options(engine_test PRIVATE -Wall -Wextra)
  add_test(NAME engine COMMAND engine_test)
  return()
endif()

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
include(FindPkgConfig)
pkg_check_modules(SDL REQUIRED SDL2_image SDL2_ttf sdl2)
list(REMOVE_ITEM SDL_STATIC_LDFLAGS -pthread)   # psp-g++ does not know it and has the library anyway

add_executable(puzzle src/main.cpp src/GameApp.cpp src/GameEngine.cpp src/Resources.cpp src/Screen.cpp)
target_include_directories(puzzle PRIVATE ${SDL_STATIC_INCLUDE_DIRS})
target_compile_options(puzzle PRIVATE -Wall -Wextra)
target_link_libraries(puzzle PRIVATE ${SDL_STATIC_LDFLAGS} pspctrl)

set(DIST ${CMAKE_BINARY_DIR}/15Puzzle)        # the folder that goes to PSP/GAME
create_pbp_file(TARGET puzzle TITLE "15 Puzzle" VERSION 01.10 BUILD_PRX
  ICON_PATH ${CMAKE_SOURCE_DIR}/artwork/icon0.png OUTPUT_DIR ${DIST})
add_custom_command(TARGET puzzle POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets ${DIST}/Res
  COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/LICENSE ${DIST}/LICENSE.txt
  COMMAND ${CMAKE_NM} $<TARGET_FILE:puzzle> > ${CMAKE_BINARY_DIR}/symbols.txt)      # the emulator test reads the board through it
