#include "../../includes/entity/Goblin.h"
#include <random>
#include <iostream>
#include <cmath>
#include <cfloat>

void Goblin::spawnGoblin() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 100);
    std::uniform_real_distribution<float> distfloat(0.5, 1.5);
    float x = dist(gen)%static_cast<int>(GetScreenWidth()/32.0f);
    float y = dist(gen)%static_cast<int>(GetScreenHeight()/32.0f);
    Vector2 position({x, y});
    positions.push_back(position);
    speeds.push_back(distfloat(gen));
    state.push_back("running");
    healths.push_back(100.0f);
    lookingRight.push_back(true);
    isDead.push_back(false);
    isAttacking.push_back(false);
    hurtTimers.push_back(0.0f);
    deathTimers.push_back(0.0f);
    attackTimers.push_back(0.0f);
}

void Goblin::drawGoblins(int frameNumber) {
    for (int i = 0; i < spawnedCount; i++) {
        Color near = (i == nearestToPlayerIndex && sharpEye) ? BLUE : WHITE;
        std::vector<Texture2D>* frames = textures[state[i]];
        if(frames == nullptr) {
            return;
        }
        int currentFrame = (state[i] == "hurt") ? static_cast<int>(hurtTimers[i]/5)%7 : 
                            (state[i] == "dead") ? static_cast<int>(deathTimers[i]/5)%7 : 
                            (state[i] == "attacking") ? static_cast<int>(attackTimers[i]/5)%7 : 
                            (state[i] == "running") ? static_cast<int>(frameNumber/10)%8 : 0;
        float offset = 16 + (currentFrame * 64.0f) + (currentFrame * 32.0f);
        Rectangle source = {
            offset, 0,
            lookingRight[i] ? 64.0f : -64.0f, 64.0f
        };
        Rectangle dest = {
            positions[i].x*32.0f, positions[i].y*32.0f,
            128, 128
        };
        DrawRectangle(positions[i].x*32+48,(positions[i].y*32)+32,32,5,BLACK);
        DrawRectangle(positions[i].x*32+48,(positions[i].y*32)+32,static_cast<int>(healths[i]*32/100),5,RED);
        DrawTexturePro(frames->at(0), source, dest, Vector2({0,0}), 0.0f, near);
    }
}

void Goblin::update(int frameNumber) {
    if (frameNumber % 160 == 0 && spawnedCount < count) {
        spawnGoblin();
        spawnedCount++;
    }
    for (int i = 0; i < spawnedCount; i++) {
        if (isDead[i]) {
            deathTimers[i] += 1.0f;
            if (deathTimers[i] >= 5.0f * 7.0f) {
                positions.erase(positions.begin() + i);
                state.erase(state.begin() + i);
                isDead.erase(isDead.begin() + i);
                lookingRight.erase(lookingRight.begin() + i);
                isAttacking.erase(isAttacking.begin() + i);
                healths.erase(healths.begin() + i);
                speeds.erase(speeds.begin() + i);
                hurtTimers.erase(hurtTimers.begin() + i);
                deathTimers.erase(deathTimers.begin() + i);
                spawnedCount--;
                count--;
            }
        } else if (state[i] == "hurt") {
            hurtTimers[i] += 1.0f;
            if (hurtTimers[i] >= 5.0f * 7.0f) {
                state[i] = "running";
                hurtTimers[i] = 0.0f;
            }
        } else if (state[i] == "attacking") {
            isAttacking[i] = true;
            attackTimers[i] += 1.0f;
            if (attackTimers[i] >= 5.0f * 7.0f) {
                state[i] = "running";
                attackTimers[i] = 0.0f;
                isAttacking[i] = false;
            }
        }
    }
    drawGoblins(frameNumber);
}

void Goblin::changeCount(int newCount) {
    count = newCount;
}

void Goblin::clearGoblins() {
   positions.clear();
   state.clear();
   lookingRight.clear();
   isAttacking.clear();
   healths.clear();
   isDead.clear();
   spawnedCount = 0;
}

void Goblin::updatePlayerPosition(Vector2 playerPos) {
    for (int i = 0; i < spawnedCount; i++) {
        if (state[i] == "hurt") continue;
        if (state[i] == "dead") continue;
        if (state[i] == "attacking") continue;
        Vector2 goblinPos = positions[i];
        if (goblinPos.x < playerPos.x-2.5) {
            goblinPos.x += speeds[i] * GetFrameTime();
            lookingRight[i] = true;
        } else if (goblinPos.x > playerPos.x-0.5) {
            goblinPos.x -= speeds[i] * GetFrameTime();
            lookingRight[i] = false;
        }
        if (goblinPos.y < playerPos.y-.5) {
            goblinPos.y += speeds[i] * GetFrameTime();
        } else if (goblinPos.y > playerPos.y-0.5) {
            goblinPos.y -= speeds[i] * GetFrameTime();
        }
        positions[i] = goblinPos;
    }
}

void Goblin::takeDamage(AttackData attackData) {
    for (int i = 0; i < spawnedCount; i++) {
        Vector2 goblinPos = positions[i];
        Rectangle goblinRec = {goblinPos.x+1.5f, goblinPos.y+1.5f, 1, 1};
        Rectangle attackRec = {attackData.position.x, attackData.position.y, attackData.dimension.x, attackData.dimension.y};
        if (CheckCollisionRecs(goblinRec, attackRec)) {
            healths[i] -= attackData.damage;
            state[i] = "hurt";
            if (healths[i] <= 0) {
                score += 100 * speeds[i]/5.0f;
                isDead[i] = true;
                state[i] = "dead";
            }
        }
    }
}

AttackData Goblin::attack(Vector2 playerPos) {
    Rectangle playerRec = {playerPos.x, playerPos.y, 2.0f, 2.0f};
    for (int i = 0; i < spawnedCount; i++) {
        Vector2 goblinPos = (lookingRight[i]) ? Vector2({positions[i].x+2.5f, positions[i].y+1.5f}) : Vector2({positions[i].x+0.5f, positions[i].y+1.5f});
        Rectangle goblinRec = {goblinPos.x, goblinPos.y, 1, 1};
        if (CheckCollisionRecs(goblinRec, playerRec)) {
            if (isAttacking[i]) continue;
            if (isDead[i]) continue;
            state[i] = "attacking";
            AttackData attackData;
            attackData.damage = damage;
            return attackData;
        }
    }
    return AttackData{0, Vector2({0, 0}), Vector2({0, 0})};
}

void Goblin::setNearestGoblinIndex(Vector2 playerPos) {
    int nearestIndex = -1;
    minDistance = FLT_MAX;
    for (int i = 0; i < spawnedCount; i++) {
        if (isDead[i]) continue;
        Vector2 goblinPos = positions[i];
        float distance = std::sqrt(std::pow(goblinPos.x - playerPos.x, 2) + std::pow(goblinPos.y - playerPos.y, 2));
        if (distance < minDistance) {
            nearestIndex = i;
            minDistance = distance;
        }
    }
    nearestToPlayerIndex = nearestIndex;
}

GoblinData Goblin::getNearestGoblinData(Vector2 swordHitbox) {
    GoblinData nearestGoblinData;
    if (nearestToPlayerIndex == -1 || spawnedCount == 0) return nearestGoblinData;
    nearestGoblinData.isEmpty = false;
    nearestGoblinData.position = positions[nearestToPlayerIndex];
    nearestGoblinData.dimension = dimension;
    nearestGoblinData.distance = minDistance;
    nearestGoblinData.health = healths[nearestToPlayerIndex];
    nearestGoblinData.speed = speeds[nearestToPlayerIndex];
    nearestGoblinData.lookingRight = lookingRight[nearestToPlayerIndex];

    Vector2 goblinPos = positions[nearestToPlayerIndex];
    Rectangle goblinRec = {goblinPos.x+1.5f, goblinPos.y+1.5f, 1, 1};
    Rectangle attackRec = {swordHitbox.x, swordHitbox.y, 2, 1};
    nearestGoblinData.isInRange = CheckCollisionRecs(goblinRec, attackRec);

    nearestGoblinData.isAttacking = isAttacking[nearestToPlayerIndex];
    nearestGoblinData.damage = damage;
    return nearestGoblinData;
}

void Goblin::setSharpEye(bool newSharpEye) {
    sharpEye = newSharpEye;
}

int Goblin::getScore() {
    return score;
}
