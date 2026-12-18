cmake_minimum_required(VERSION 3.26)
project(hunt C CXX)

find_package(SDL3 REQUIRED)
find_package(SDL3_ttf REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(hunt)

target_sources(hunt
PRIVATE
  main.c
  board.c
  board.h
  player.c
  player.h
  framework/app_base.c
  framework/app_base.h
  framework/util.c
  framework/util.h
  framework/font.c
  framework/font.h
  framework/image.c
  framework/image.h
  framework/graphics.c
  framework/graphics.h
  framework/text.c
  framework/text.h
)

target_link_libraries(hunt SDL3_ttf::SDL3_ttf SDL3_image::SDL3_image SDL3::SDL3)
