#pragma once
#include "sprite.h"
#include "texture_animation.h"
#include "../utils/hashmap.h"
#include <raylib.h>

typedef struct AnimatedSprite {
    Sprite sprite;
    TextureAnimation current_animation;
    float last_update;
    struct hashmap* animations_map;
} AnimatedSprite;

AnimatedSprite animated_sprite_new(Texture2D texture, TextureAnimation* texture_animations, int texture_animations_count, const char* default_animation);
void animated_sprite_draw(AnimatedSprite* animated_sprite, Vector2 position, float ft);
void animated_sprite_free(AnimatedSprite animated_sprite);
void animated_sprite_change_animation(AnimatedSprite* animated_sprite, const char* animation_name);
