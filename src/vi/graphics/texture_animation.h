#pragma once
#include "stdlib.h"
#include "raylib.h"
#include <stdint.h>
#include <string.h>
#include "../utils/hashmap.h"

typedef struct TextureAnimation {
    const char* name;
    Rectangle* src_rects;
    float delay;
    int total_frames;
    int current_frame;
} TextureAnimation;

TextureAnimation texture_animation_new(Rectangle* src_rects, int total_frames, float delay, const char* name);
void texture_animation_free(void* src_rect);
int texture_animation_compare(const void *a, const void *b, void *udata);
uint64_t texture_animation_hash(const void* item, uint64_t seed0, uint64_t seed1);
