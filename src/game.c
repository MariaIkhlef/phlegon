#include "raylib.h"
#include "vi/graphics/animated_sprite.h"
#include "vi/graphics/texture_animation.h"
void game_init() {
    InitWindow(180*8, 120*8, "Phlegon");
    SetTargetFPS(60);
}

int main() {
    game_init();

    Rectangle src_rects[4] = {{64, 0, 16, 32}, {64, 32, 16, 32}, {64, 64, 16, 32}, {64, 32, 16, 32}};
    TextureAnimation animation = texture_animation_new(src_rects, 4, 0.2, "default");
    AnimatedSprite animated_sprite = animated_sprite_new(
        LoadTexture("../res/textures/kyan.png"),
        &animation,
        1,
        "default");


    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        animated_sprite_draw(&animated_sprite, (Vector2){50, 50}, GetFrameTime());
        EndDrawing();
    }
    return 0;
}
