#pragma once
#include <raylib.h>
#include <vector>
#include <unordered_map>
#include <string>
#include "../utilities/AttackData.h"

class Player {
private:
    Vector2 position;
    Vector2 dimension;
    float health = 100;
    std::string state;
    bool lookingRight = true;
    bool isAttacking = false;
    bool attackingDone = true;
    float speed = 5;
    float damage = 10;
    std::unordered_map<std::string, std::vector<Texture2D>*> textures;
    void drawPlayer(int frameNumber);
    int initialFrameNumber = 0;

public:
    Player() = default;
    Player(Vector2 position, Vector2 dimension, std::unordered_map<std::string, std::vector<Texture2D>*> textures) : position(position), dimension(dimension), textures(textures) {}
    void update(int frameNumber);
    void setPosition(Vector2 pos);
    Vector2 getPosition();
    void takeDamage(float damage);
    void heal(float healAmount);
    AttackData attack(int frameNumber);
};