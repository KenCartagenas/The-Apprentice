#include "../../includes/player/Player.h"
#include <raylib.h>
#include <iostream>
#include <cmath>
#include <algorithm>

void Player::drawPlayer(int frameNumber) {
    int fps = (isAttacking) ? 4 : 5;
    std::string newState = (isEntity) ? "entity_" + state : state;
    std::vector<Texture2D>* frames = textures[newState];
    if(frames == nullptr) {
        return;
    }
    int currentFrame = ((frameNumber-initialFrameNumber)/fps)%8;
    float offset = 16 + (currentFrame * 64.0f) + (currentFrame * 32.0f);

    Rectangle source = {
        offset, 0,
        lookingRight ? 64.0f : -64.0f, 64.0f
    };
    Rectangle dest = {
        (position.x-3)*32.0f, (position.y-3)*32.0f,
        256, 256
    };

    DrawTexturePro(frames->at(0), source, dest, Vector2({0,0}), 0.0f, WHITE);
    DrawRectangle(16, 16, 256, 16, BLACK);
    DrawRectangle(16, 16, static_cast<int>(health*256/100), 16, Color{0,150,0,255});
    DrawRectangle(16, 32, 256, 16, BLACK);
    DrawRectangle(16, 32, static_cast<int>(stamina*256/100), 16, BLUE);
    DrawRectangle(16, 48, 256, 16, BLACK);
    DrawRectangle(16, 48, static_cast<int>(controlMana*256/100), 16, YELLOW);
}

void Player::move(int frameNumber) {
    float screenWidth = (float)std::ceil(GetScreenWidth() / 32.0f);
    float screenHeight = (float)std::ceil(GetScreenHeight() / 32.0f);
    if(((IsKeyPressed(KEY_SPACE) && isControllable) || movement == "attack") || !attackingDone) {
        state = "attacking";
        isAttacking = true;
        if(attackingDone) initialFrameNumber = frameNumber;
        attackingDone = false;
    }
    if (IsKeyPressed(KEY_E) && stamina > 0) sharpEye = !sharpEye;
    if (sharpEye && frameNumber-lastSharpEyeChange > 6) {
        stamina -= 1;
        lastSharpEyeChange = frameNumber;
    }
    if (stamina <= 0) {
        stamina = 0;
        sharpEye = false;
    }
    
    if (!isAttacking) {
        if ((IsKeyDown(KEY_W) && isControllable) || movement == "up" || movement == "up_left" || movement == "up_right") {
            position.y -= speed * GetFrameTime();
            state = "running";
        }
        if ((IsKeyDown(KEY_S) && isControllable) || movement == "down" || movement == "down_left" || movement == "down_right") {
            position.y += speed * GetFrameTime();
            state = "running";
        }
        if ((IsKeyDown(KEY_A) && isControllable) || movement == "left" || movement == "up_left" || movement == "down_left") {
            position.x -= speed * GetFrameTime();
            lookingRight = false;
            state = "running";
        } 
        if ((IsKeyDown(KEY_D) && isControllable) || movement == "right" || movement == "up_right" || movement == "down_right") {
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
    position.x = std::clamp(position.x, 0.0f, screenWidth - dimension.x/32.0f);
    position.y = std::clamp(position.y, 0.0f, screenHeight - dimension.y/32.0f);
}

void Player::update(int frameNumber) {
    move(frameNumber);
    drawPlayer(frameNumber);
    if (!isAttacking) state = "idle";
    movement.clear();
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
    if (health > 100) health = 100;
}

void Player::setDamage(float amount) {
    damage += amount;
    if(damage > 100) damage = 100;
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

PlayerData Player::getPlayerData() {
    PlayerData playerData;
    playerData.position = position;
    playerData.dimension = dimension;
    playerData.health = health;
    playerData.stamina = stamina;
    playerData.state = state;
    playerData.lookingRight = lookingRight;
    playerData.isSprinting = (speed > 5);
    playerData.isAttacking = isAttacking;
    playerData.attackingDone = attackingDone;
    playerData.speed = speed;
    playerData.damage = damage;

    return playerData;
}

void Player::getMove(std::string move, int frameNumber) {
    movement = move;
    update(frameNumber);
}

void Player::toggleIsEntity() {
    isEntity = true;
}

void Player::setIsControllable(bool control) {
    isControllable = control;
}

bool Player::getSharpEye() {
    return sharpEye;
}

void Player::reduceControlMana(float usedControlMana) {
    controlMana -= usedControlMana;
    if (controlMana <= 0) controlMana = 0;
}

float Player::getControlMana() {
    return controlMana;
}

int Player::getHealth() {
    return health;
}

bool Player::getIsAttackingDone() {
    return attackingDone;
}
