#include "sprite.h"

Sprite sprite_new(Texture2D texture) {
    Sprite sprite = {.texture = texture, .offset={0, 0}, .origin={0, 0}, .rotation=0.0, .scale={4, 4}, .tint = WHITE, .source_rect={0, 0, texture.width, texture.height}};
    return sprite;
}

void sprite_draw(Sprite sprite, Vector2 position) {
    DrawTexturePro(sprite.texture, sprite.source_rect, (Rectangle){position.x + sprite.offset.x, position.y + sprite.offset.y, sprite.source_rect.width * sprite.scale.x, sprite.source_rect.height * sprite.scale.y}, sprite.origin, sprite.rotation, sprite.tint);
}
