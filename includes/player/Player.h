#pragma once
#include <raylib.h>
#include <vector>
#include <unordered_map>
#include <string>
#include "../utilities/AttackData.h"
#include "../utilities/PlayerData.h"

class Player {
private:
    Vector2 position;
    Vector2 dimension;
    float health = 100;
    float stamina = 100;
    std::string state;
    bool lookingRight = true;
    bool isAttacking = false;
    bool attackingDone = true;
    bool isEntity = false;
    bool isControllable = true;
    float speed = 5;
    float damage = 10;
    std::unordered_map<std::string, std::vector<Texture2D>*> textures;
    void drawPlayer(int frameNumber);
    void move(int frameNumber);
    int initialFrameNumber = 0;
    int lastSpeedChange = 0;
    std::string movement = "";

public:
    Player() = default;
    Player(Vector2 position, Vector2 dimension, std::unordered_map<std::string, std::vector<Texture2D>*> textures) : position(position), dimension(dimension), textures(textures) {}
    void update(int frameNumber);
    void setPosition(Vector2 pos);
    Vector2 getPosition();
    void takeDamage(AttackData attackData);
    void heal(float healAmount);
    void setDamage(float amount);
    void refreshStamina();
    AttackData attack(int frameNumber);
    PlayerData getPlayerData();
    void getMove(std::string move, int frameNumber);
    void toggleIsEntity();
    void setIsControllable(bool control);
};