#pragma once
#include <raylib.h>

struct GoblinData {
    bool isEmpty = true;
    Vector2 position;
    Vector2 dimension;
    float distance;
    float health;
    float speed;
    bool lookingRight;
    bool isAttacking;
    bool isInRange;
    float damage;
};