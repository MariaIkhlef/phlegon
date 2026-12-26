#include "collision_shape.h"
#include <stdio.h>
#define MIN(a, b)((a<b)?a:b)
#define MAX(a, b)((a>b)?a:b)

CollisionBox collision_box_new(Vector3 size) {
    CollisionBox box = {.offset = {0, 0, 0}, .movable = 1, .size = size};
    return box;
}

void collision_box_handle_collisions(CollisionBox a, CollisionBox b, Vector3 *pos_a, Vector3 *pos_b) {
    Vector3 a_min = {.x = pos_a->x + a.offset.x, .y = pos_a->y + a.offset.y, .z = pos_a->z + a.offset.z};
    Vector3 a_max = {.x = pos_a->x + a.offset.x + a.size.x, .y = pos_a->y + a.offset.y + a.size.y, .z = pos_a->z + a.offset.z + a.size.z};
    Vector3 b_min = {.x = pos_b->x + b.offset.x, .y = pos_b->y + b.offset.y, .z = pos_b->z + b.offset.z};
    Vector3 b_max = {.x = pos_b->x + b.offset.x + b.size.x, .y = pos_b->y + b.offset.y + b.size.y, .z = pos_b->z + b.offset.z + b.size.z};
    float x_overlay = MIN(a_max.x, b_max.x) - MAX(a_min.x, b_min.x);
    float y_overlay = MIN(a_max.y, b_max.y) - MAX(a_min.y, b_min.y);
    float z_overlay = MIN(a_max.z, b_max.z) - MAX(a_min.z, b_min.z);
    printf("x_overlay : %f \n", x_overlay);
    printf("y_overlay : %f \n", y_overlay);
    printf("z_overlay : %f \n", z_overlay);
    printf("--------------\n");
    if (x_overlay <= 0 || y_overlay <= 0 || z_overlay <= 0) return; // return if no overlay (no collision)
    float min_overlay = x_overlay;
    int axis = 0;
    if (y_overlay < min_overlay) {
        min_overlay = y_overlay;
        axis = 1;
    }
    if (z_overlay < min_overlay) {
        min_overlay = z_overlay;
        axis = 2;
    }
    if (axis == 0) {
        (a_max.x > b_max.x ? pos_a : pos_b)->x += min_overlay / 2;
        (a_max.x < b_max.x ? pos_a : pos_b)->x -= min_overlay / 2;
    }
    if (axis == 1) {
        (a_max.y > b_max.y ? pos_a : pos_b)->y += min_overlay / 2;
        (a_max.y < b_max.y ? pos_a : pos_b)->y -= min_overlay / 2;
    }
    if (axis == 2) {
        (a_max.z > b_max.z ? pos_a : pos_b)->z += min_overlay / 2;
        (a_max.z < b_max.z ? pos_a : pos_b)->z -= min_overlay / 2;
    }
}
