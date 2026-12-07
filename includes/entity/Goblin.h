#pragma once
#include <vector>
#include <raylib.h>
#include <string>
#include <unordered_map>
#include "../utilities/TextureAsset.h"
#include "../utilities/AttackData.h"

class Goblin {
private:
    int count = 0;
    int spawnedCount = 0;
    std::vector<Vector2> positions;
    std::vector<float> healths;
    Vector2 dimension;
    std::unordered_map<std::string, std::vector<Texture2D>*> textures;
    std::vector<std::string> state;
    std::vector<bool> lookingRight;
    std::vector<bool> isAttacking;
    float speed = 1;
    float damage = 5;
    void spawnGoblin();
    void drawGoblins(int frameNumber);

public:
    Goblin() = default;
    Goblin(int count, Vector2 dimension, std::unordered_map<std::string, std::vector<Texture2D>*> textures) : 
    count(count), dimension(dimension), textures(textures) {}
    void update(int frameNumber);
    int getCount() {
        return count;
    }
    void changeCount(int newCount) {
        count = newCount;
    }
    void clearGoblins() {
        positions.clear();
        state.clear();
        lookingRight.clear();
        isAttacking.clear();
        healths.clear();
        spawnedCount = 0;
    }
    void updatePlayerPosition(Vector2 playerPos) {
        for (int i = 0; i < spawnedCount; i++) {
            Vector2 goblinPos = positions[i];
            if (goblinPos.x < playerPos.x-1) {
                goblinPos.x += speed * GetFrameTime();
                lookingRight[i] = true;
            } else if (goblinPos.x > playerPos.x-1) {
                goblinPos.x -= speed * GetFrameTime();
                lookingRight[i] = false;
            }
            if (goblinPos.y < playerPos.y-1) {
                goblinPos.y += speed * GetFrameTime();
            } else if (goblinPos.y > playerPos.y-1) {
                goblinPos.y -= speed * GetFrameTime();
            }
            positions[i] = goblinPos;
        }
    }
    void takeDamage(AttackData attackData) {
        for (int i = 0; i < spawnedCount; i++) {
            Vector2 goblinPos = positions[i];
            Rectangle goblinRec = {goblinPos.x+2, goblinPos.y+1, 1, 1};
            Rectangle attackRec = {attackData.position.x, attackData.position.y, attackData.dimension.x, attackData.dimension.y};
            if (CheckCollisionRecs(goblinRec, attackRec)) {
                healths[i] -= attackData.damage;
                if (healths[i] <= 0) {
                    positions.erase(positions.begin() + i);
                    state.erase(state.begin() + i);
                    lookingRight.erase(lookingRight.begin() + i);
                    isAttacking.erase(isAttacking.begin() + i);
                    healths.erase(healths.begin() + i);
                    spawnedCount--;
                    count--;
                }
            }
        }
    }
};