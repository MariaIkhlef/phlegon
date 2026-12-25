#include "texture_animation.h"


TextureAnimation texture_animation_new(Rectangle *src_rects, int total_frames, float delay, const char* name) {
    TextureAnimation texture_animation = {.total_frames = total_frames, .delay=delay, .current_frame=0, .name = name};
    texture_animation.src_rects = malloc(sizeof(Rectangle) * total_frames);

    for (int i=0;i<total_frames;i++) {
        texture_animation.src_rects[i] = src_rects[i];
    }
    return texture_animation;
}

void texture_animation_free(void* src_rect) {
    free(src_rect);
}

int texture_animation_compare(const void *a, const void *b, void *udata) {
    const TextureAnimation *ta = a;
    const TextureAnimation *tb = b;
    return strcmp(ta->name, tb->name);
}
uint64_t texture_animation_hash(const void* item, uint64_t seed0, uint64_t seed1) {
    const TextureAnimation *ta = item;
    return hashmap_sip(ta->name, strlen(ta->name), seed0, seed1);
}
