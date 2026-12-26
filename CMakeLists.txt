cmake_minimum_required(VERSION 3.24)
project(phlegon)

set(SOURCE_FILES
    src/game.c
    src/vi/graphics/sprite.c
    src/vi/graphics/animated_sprite.c
    src/vi/graphics/texture_animation.c
    src/vi/utils/hashmap.c
    src/vi/physics/collision_shape.c)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME} raylib)
