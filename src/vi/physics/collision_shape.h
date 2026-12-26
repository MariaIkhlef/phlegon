#pragma once
#include "raylib.h"
#include "raymath.h"

typedef struct CollisionBox {
    Vector3 offset;
    Vector3 size;
    bool movable;
} CollisionBox;

CollisionBox collision_box_new(Vector3 size, bool movable);
void collision_box_handle_collisions(CollisionBox a, CollisionBox b, Vector3* pos_a, Vector3* pos_b);
