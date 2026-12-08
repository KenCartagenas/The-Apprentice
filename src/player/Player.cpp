#include "../../includes/player/Player.h"
#include <raylib.h>
#include <iostream>

void Player::drawPlayer(int frameNumber) {
    int fps = (isAttacking) ? 4 : 5;
    std::vector<Texture2D>* frames = textures[state];
    if(frames == nullptr) {
        return;
    }
    int currentFrame = ((frameNumber-initialFrameNumber)/fps)%8;
    float offset = 16 + (currentFrame * 64.0f) + (currentFrame * 32.0f);
    //if (isAttacking) {
    //    Vector2 attackPosition = (lookingRight) ? Vector2({position.x+3, position.y+1}) : Vector2({position.x-3, position.y+1});
    //    DrawRectangle(
    //        attackPosition.x * 32,
    //        attackPosition.y * 32,
    //        2 * 32,
    //        1 * 32,
    //        RED
    //    );
    //}
    
    Rectangle source = {
        offset, 0,
        lookingRight ? 64.0f : -64.0f, 64.0f
    };
    Rectangle dest = {
        (position.x-3)*32.0f, (position.y-3)*32.0f,
        256, 256
    };
    //DrawRectangle((position.x)*32,(position.y)*32,64,64,BLACK);
    DrawTexturePro(frames->at(0), source, dest, Vector2({0,0}), 0.0f, WHITE);
    DrawRectangle(16, 16, 256, 16, BLACK);
    DrawRectangle(16, 16, static_cast<int>(health*256/100), 16, Color{0,150,0,255});
    DrawRectangle(16, 32, 192, 16, BLACK);
    DrawRectangle(16, 32, static_cast<int>(stamina*192/100), 16, BLUE);
}

void Player::update(int frameNumber) {
    if(IsKeyPressed(KEY_SPACE) || !attackingDone) {
        state = "attacking";
        isAttacking = true;
        if(attackingDone) initialFrameNumber = frameNumber;
        attackingDone = false;
    }
    if (IsKeyDown(KEY_LEFT_SHIFT) && stamina > 0) {
        speed = 10;
        if (frameNumber-lastSpeedChange > 3) {
            stamina -= 1;
            lastSpeedChange = frameNumber;
        }
        if (stamina <= 0) stamina = 0;
    }
    
    if (!isAttacking) {
        if (IsKeyDown(KEY_W)) {
            position.y -= speed * GetFrameTime();
            state = "running";
        }
        if (IsKeyDown(KEY_S)) {
            position.y += speed * GetFrameTime();
            state = "running";
        }
        if (IsKeyDown(KEY_A)) {
            position.x -= speed * GetFrameTime();
            lookingRight = false;
            state = "running";
        } 
        if (IsKeyDown(KEY_D)) {
            position.x += speed * GetFrameTime();
            lookingRight = true;
            state = "running";
        }
    } else {
        if(((frameNumber-initialFrameNumber)/4)%8 == 7) {
            isAttacking = false;
            attackingDone = true;
        }
    }
    drawPlayer(frameNumber);
    if (!isAttacking) state = "idle";
    speed = 5;
}

void Player::setPosition(Vector2 pos)
{
    position = pos;
}

Vector2 Player::getPosition() {
    return position;
}

void Player::takeDamage(AttackData attackData) {
    health -= attackData.damage;
    if (health < 0) health = 0;
}

void Player::heal(float healAmount) {
    health += healAmount;
}

void Player::refreshStamina() {
    stamina = 100;
}

AttackData Player::attack(int frameNumber) {
    if (!isAttacking) {
        isAttacking = true;
        attackingDone = false;
        state = "attacking";
        initialFrameNumber = frameNumber;
    }
    AttackData attackData;
    attackData.damage = damage;
    attackData.position = (lookingRight) ? Vector2({position.x+3, position.y+1}) : Vector2({position.x-3, position.y+1});
    attackData.dimension = Vector2({2, 1});
    return attackData;
}
