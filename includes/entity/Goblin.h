#pragma once
#include <vector>
#include <raylib.h>
#include <string>
#include <unordered_map>
#include "../utilities/TextureAsset.h"
#include "../utilities/AttackData.h"
#include "../utilities/GoblinData.h"

class Goblin {
private:
    int count = 0;
    int spawnedCount = 0;
    std::vector<Vector2> positions;
    std::vector<float> healths;
    Vector2 dimension;
    std::unordered_map<std::string, std::vector<Texture2D>*> textures;
    std::vector<std::string> state;
    std::vector<bool> isDead;
    std::vector<bool> lookingRight;
    std::vector<bool> isAttacking;
    std::vector<float> speeds;
    std::vector<float> hurtTimers;
    std::vector<float> deathTimers;
    std::vector<float> attackTimers;
    float damage = 5;
    void spawnGoblin();
    void drawGoblins(int frameNumber);
    int nearestToPlayerIndex = -1;
    float minDistance = 0.0f;
    bool sharpEye = false;
    int score = 0;

public:
    Goblin() = default;
    Goblin(int count, Vector2 dimension, std::unordered_map<std::string, std::vector<Texture2D>*> textures) : 
    count(count), dimension(dimension), textures(textures) {}
    void update(int frameNumber);
    int getCount() {
        return count;
    }
    void changeCount(int newCount);
    void clearGoblins();
    void updatePlayerPosition(Vector2 playerPos);
    void takeDamage(AttackData attackData);
    AttackData attack(Vector2 playerPos);
    void setNearestGoblinIndex(Vector2 playerPos);
    GoblinData getNearestGoblinData(Vector2 swordHitbox);
    void setSharpEye(bool newSharpEye);
    int getScore();
};