#include "animated_sprite.h"
#include "texture_animation.h"

AnimatedSprite animated_sprite_new(Texture2D texture, TextureAnimation* texture_animations, int texture_animations_count, const char* default_animation) {
    AnimatedSprite animated_sprite = {.sprite = sprite_new(texture), .last_update = 0};

    struct hashmap* map = hashmap_new(sizeof(TextureAnimation), 0, 0, 0, texture_animation_hash, texture_animation_compare, texture_animation_free, NULL);
    for (int i=0;i<texture_animations_count;i++) {
        hashmap_set(map, &texture_animations[i]);
    }
    animated_sprite.current_animation = *(TextureAnimation*)hashmap_get(map, &(TextureAnimation){.name=default_animation});
    animated_sprite.sprite.source_rect = animated_sprite.current_animation.src_rects[0];
    animated_sprite.animations_map = map;
    return animated_sprite;
}

void animated_sprite_draw(AnimatedSprite* animated_sprite, Vector2 position, float ft) {

    if (animated_sprite->last_update > animated_sprite->current_animation.delay) {
        animated_sprite->last_update = 0;
        if (animated_sprite->current_animation.current_frame < animated_sprite->current_animation.total_frames - 1) {
            animated_sprite->current_animation.current_frame++;
        } else {
            animated_sprite->current_animation.current_frame = 0;
        }
        animated_sprite->sprite.source_rect = animated_sprite->current_animation.src_rects[animated_sprite->current_animation.current_frame];
    } else {
        animated_sprite->last_update += ft;
    }

    sprite_draw(animated_sprite->sprite, position);
}
void animated_sprite_free(AnimatedSprite animated_sprite) {
    hashmap_free(animated_sprite.animations_map);
}
void animated_sprite_change_animation(AnimatedSprite* animated_sprite, const char* animation_name) {
    animated_sprite->current_animation = *(TextureAnimation*)hashmap_get(animated_sprite->animations_map, &(TextureAnimation){.name = animation_name});
}
