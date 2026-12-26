#include "raylib.h"
#include "vi/physics/collision_shape.h"
#include "vi/graphics/sprite.h"

void game_init() {
    InitWindow(180*8, 120*8, "Phlegon");
    SetTargetFPS(60);
}

struct body {
    CollisionBox box;
    Sprite sprite;
    Vector3 position;
};

void body_a_control(struct body* a) {
    if (IsKeyDown(KEY_UP)) a->position.y -= 2;
    if (IsKeyDown(KEY_DOWN)) a->position.y += 2;
    if (IsKeyDown(KEY_RIGHT)) a->position.x += 2;
    if (IsKeyDown(KEY_LEFT)) a->position.x -= 2;
}

int main() {
    game_init();

    Texture2D texture = LoadTexture("../res/textures/square.png");
    Sprite sprite = sprite_new(texture);
    sprite.scale = (Vector2){4, 4};
    struct body a = {.sprite = sprite, .box = collision_box_new((Vector3){64, 64, 64}, 1), .position = {0, 0, 0}};
    struct body b = {.sprite = sprite, .box = collision_box_new((Vector3){64, 64, 64}, 0), .position = {100, 100, 0}};

    while(!WindowShouldClose()) {
        body_a_control(&a);
        collision_box_handle_collisions(a.box, b.box, &a.position, &b.position);
        BeginDrawing();
        sprite_draw(a.sprite, (Vector2){a.position.x, a.position.y});
        sprite_draw(a.sprite, (Vector2){b.position.x, b.position.y});
        ClearBackground(DARKGRAY);
        EndDrawing();
    }
    return 0;
}
