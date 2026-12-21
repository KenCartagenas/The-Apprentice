#pragma once
#include <raylib.h>
#include <string>

struct PlayerData {
    Vector2 position;
    Vector2 dimension;
    float health;
    float stamina;
    std::string state;
    bool lookingRight;
    bool isSprinting;
    bool isAttacking;
    bool attackingDone;
    float speed;
    float damage;
};