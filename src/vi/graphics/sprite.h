#pragma once
#include "raylib.h"

typedef struct Sprite {
    Texture2D texture;
    Rectangle source_rect;
    Color tint;
    Vector2 offset;
    Vector2 scale;
    Vector2 origin;
    float rotation;
} Sprite;

Sprite sprite_new(Texture2D texture);
void sprite_draw(Sprite sprite, Vector2 position);
