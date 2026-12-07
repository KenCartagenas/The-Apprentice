#include "../../includes/entity/Goblin.h"
#include <random>

void Goblin::spawnGoblin() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 100);
    float x = (dist(gen)%2==0) ? 0: dist(gen)%static_cast<int>(GetScreenWidth()/32.0f);
    float y = (dist(gen)%2==0) ? 0: dist(gen)%static_cast<int>(GetScreenHeight()/32.0f);
    Vector2 position({x, y});
    positions.push_back(position);
    state.push_back("running");
    healths.push_back(100.0f);
    lookingRight.push_back(true);
    isAttacking.push_back(false);
}

void Goblin::drawGoblins(int frameNumber) {
    for (int i = 0; i < spawnedCount; i++) {
        std::vector<Texture2D>* frames = textures[state[i]];
        if(frames == nullptr) {
            return;
        }
        int currentFrame = (frameNumber/15)%8;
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
        DrawRectangle((positions[i].x+2)*32,(positions[i].y+1)*32,32,32,BLACK);
        DrawTexturePro(frames->at(0), source, dest, Vector2({0,0}), 0.0f, WHITE);
    }
}

void Goblin::update(int frameNumber) {
    if (frameNumber % 60 == 0 && spawnedCount < count) {
        spawnGoblin();
        spawnedCount++;
    }
    drawGoblins(frameNumber);
}