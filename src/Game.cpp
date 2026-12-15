#include <raylib.h>
#include <memory>
#include <iostream>
#include <utility>
#include <algorithm>
#include "../includes/screen/MainMenu.h"
#include "../includes/screen/GameMap.h"
#include "../includes/screen/Lobby.h"
#include "../includes/Game.h"
#include "../includes/utilities/TextureHandler.h"
#include "../includes/utilities/PlayerData.h"


void Game::showMainMenu(int frameNumber) {
    std::vector<std::string> options({"loadGameSelector", "startGameSelector", "exitGameSelector"});
    if (IsKeyPressed(KEY_ENTER)) {
        switch (mainMenuChoice) {
            case 1:
                startGame = true;
                break;
            case 2:
                shouldClose = true;
            default:
                break;
        }
    }
    if (IsKeyPressed(KEY_DOWN) && mainMenuChoice < options.size()-1) {
        mainMenuRenderer.setTexture(options[mainMenuChoice], textureHandlerPtr->getTexture("graySelector"));
        mainMenuChoice++;
        mainMenuRenderer.setTexture(options[mainMenuChoice], textureHandlerPtr->getTexture("redSelector"));
    } else if (IsKeyPressed(KEY_UP) && mainMenuChoice > 0) {
        mainMenuRenderer.setTexture(options[mainMenuChoice], textureHandlerPtr->getTexture("graySelector"));
        mainMenuChoice--;
        mainMenuRenderer.setTexture(options[mainMenuChoice], textureHandlerPtr->getTexture("redSelector"));
    }
    mainMenuRenderer.drawComponents(frameNumber);
}

void Game::advanceLevel() {
    level++;
    if (level > levelThreshold) {
        player.heal(20.0f);
        player.setDamage(100.0f);
        player.toggleIsEntity();
    }
    if (level > levelThreshold+5) player.setIsControllable(false);
    map.setBlockPathStart(map.getBlockPathEnd());
    player.setPosition(map.getBlockPathStart());
    player.refreshStamina();
    goblins.changeCount(2 + std::ceil(level * 0.5));
    goblins.clearGoblins();
    map.addDarkness(20);
    gameMapRenderer.toggleVisibility("popup");
}

void Game::update(int frameNumber) {
    if (!startGame) {
        showMainMenu(frameNumber);
        return;
    }

    if (isTraining) {
        double startTime = GetTime();
        const double timeBudget = 0.008;

        while (isTraining && (GetTime() - startTime) < timeBudget) {
            std::string output = inputRegistry.getRecentExpectedOutput();

            if (!output.empty()) {
                std::vector<float> inputs = inputRegistry.getRecentInput();
                inputRegistry.incrementLastAccessedIndex();
                epochLossSum += model.train(inputs, output);
                samplesProcessedInEpoch++;
            } else {
                displayLoss = epochLossSum / static_cast<float>(inputRegistry.size());
                currentEpoch++;

                if (displayLoss <= 0.38f || currentEpoch >= maxEpochs) {
                    isTraining = false;
                    advanceLevel();
                } else {
                    epochLossSum = 0.0f;
                    samplesProcessedInEpoch = 0;
                    inputRegistry.shuffle();
                    inputRegistry.resetLastAccessedIndex();
                }
            }
        }
        gameMapRenderer.drawComponents(frameNumber);
        if (isTraining) {
            float screenW = static_cast<float>(GetScreenWidth());
            float screenH = static_cast<float>(GetScreenHeight());
            float aspect = screenW / screenH;
            float popupH = screenH * 0.5f;
            float popupW = popupH * aspect;
            float popupX = (screenW - popupW) * 0.5f;
            float popupY = (screenH - popupH) * 0.5f;
            float boxH = popupH * 0.45f;
            float boxW = boxH * 2.8f;
            float boxX = popupX + (popupW - boxW) * 0.5f;
            float boxY = popupY + popupH * 0.25;

            float pulse = (std::sin(static_cast<float>(GetTime()) * 6.0f) + 1.0f) * 0.5f;
            Color highlightColor = ColorLerp(GOLD, ORANGE, pulse);

            DrawRectangleRec({boxX, boxY, boxW, boxH}, Fade(BLACK, 0.8f));
            DrawRectangleLinesEx({boxX, boxY, boxW, boxH}, 2.5f, highlightColor);
            int fontSize = std::max(12, static_cast<int>(boxH * 0.18f));
            const char* statusText = "Soul tranfer in progress... :)";
            int textW = MeasureText(statusText, fontSize);
            DrawText(statusText,
                     static_cast<int>(boxX + (boxW - textW) * 0.5f),
                     static_cast<int>(boxY + boxH * 0.18f),
                     fontSize, highlightColor);
            float barX = boxX + boxW * 0.08f;
            float barY = boxY + boxH * 0.55f;
            float barW = boxW * 0.84f;
            float barH = boxH * 0.24f;
            
            float progress = (inputRegistry.size() > 0)
                ? static_cast<float>(samplesProcessedInEpoch) / static_cast<float>(inputRegistry.size())
                : 0.0f;
            
            DrawRectangleRec({barX, barY, barW, barH}, DARKGRAY);
            DrawRectangleRec({barX, barY, barW * progress, barH}, GREEN);
            DrawRectangleLinesEx({barX, barY, barW, barH}, 1.5f, RAYWHITE);
        }
        return;
    }

    bool playerAtEnd = isPlayerAtEnd();
    if (playerAtEnd && goblins.getCount() == 0) {
        gameMapRenderer.toggleVisibility("popup");
        player.setPosition({-100.0f, -100.0f});

        if (inputRegistry.size() > 0 && level <= levelThreshold+5) {
            isTraining = true;
            currentEpoch = 0;
            maxEpochs = (level < 10) ? std::max(4, static_cast<int>(20 - (level * 1.5))) : 10;
            epochLossSum = 0.0f;
            displayLoss = 0.0f;
            samplesProcessedInEpoch = 0;

            inputRegistry.shuffle();
            inputRegistry.resetLastAccessedIndex();
            gameMapRenderer.drawComponents(frameNumber);
            return;
        } else {
            advanceLevel();
        }
    }

    if (IsKeyPressed(KEY_SPACE)) {
        if (player.getPlayerData().attackingDone) recordInput("attack");
        goblins.takeDamage(player.attack(frameNumber));
    } else if (frameNumber % 3 == 0 && level <= levelThreshold + 5) {
        bool up = IsKeyDown(KEY_W), down = IsKeyDown(KEY_S);
        bool left = IsKeyDown(KEY_A), right = IsKeyDown(KEY_D);
    
        if (up && left) recordInput("up_left");
        else if (up && right) recordInput("up_right");
        else if (down && left) recordInput("down_left");
        else if (down && right) recordInput("down_right");
        else if (up) recordInput("up");
        else if (down) recordInput("down");
        else if (left) recordInput("left");
        else if (right) recordInput("right");
        else if (level <= levelThreshold && frameNumber % 15 == 0) recordInput("idle");
    }
    if(level > levelThreshold+5 && goblins.getCount() == 0) player.setIsControllable(true);
    player.takeDamage(goblins.attack(player.getPosition()));
    goblins.updatePlayerPosition(player.getPosition());
    gameMapRenderer.drawComponents(frameNumber);
    goblins.update(frameNumber);
    
    bool takingOver = (level <= levelThreshold + 5) && (IsKeyDown(KEY_W) || IsKeyDown(KEY_A) ||
                    IsKeyDown(KEY_S) || IsKeyDown(KEY_D) || IsKeyPressed(KEY_SPACE));

    if (level < levelThreshold || takingOver) {
        player.update(frameNumber);
        cachedAIMove.clear();
        lastAIMove.clear();
    } else {
        if (frameNumber % 3 == 0 || cachedAIMove.empty() || cachedAIMove == "attack") {
            cachedAIMove = getInput();
        }
        if (cachedAIMove == "attack") {
            goblins.takeDamage(player.attack(frameNumber));
        }
        player.getMove(cachedAIMove, frameNumber);
    }
}

bool Game::isPlayerAtEnd() {
    Vector2 end = map.getBlockPathEnd();
    Vector2 pos = player.getPosition();
    Rectangle playerRec = { pos.x, pos.y, 2.0f, 2.0f };
    bool isHorizontalEdge = (end.y == 0 || end.y == std::ceil(GetScreenHeight() / 32.0f) - 1);
    Rectangle exitRec = {
        end.x,
        end.y,
        isHorizontalEdge ? 3.0f : 1.0f,
        isHorizontalEdge ? 1.0f : 3.0f
    };
    return CheckCollisionRecs(playerRec, exitRec);

}

void Game::init() {
    Renderer* mainMenuRendererPtr = &mainMenuRenderer;
    Renderer* gameMapRendererPtr = &gameMapRenderer;
    Renderer* lobbyRendererPtr = &lobbyRenderer;
    MainMenu mainMenu(mainMenuRendererPtr, textureHandlerPtr);
    GameMap gameMap(gameMapRendererPtr, textureHandlerPtr);
    Lobby lobby(lobbyRendererPtr, textureHandlerPtr);
    Map* mapptr = &map;
    Map* lobbyMapptr = &lobbyMap;
    mainMenu.initScreen();
    gameMap.initScreen(mapptr);
    lobby.initScreen(lobbyMapptr);
}

std::string Game::getInput() {
    float screenWidth = (float)std::ceil(GetScreenWidth()/32.0f);
    float screenHeight = (float)std::ceil(GetScreenHeight()/32.0f);
    PlayerData playerData = player.getPlayerData();
    float distanceWallUp = playerData.position.y/screenHeight;
    float distanceWallDown = (screenHeight - playerData.position.y) / screenHeight;
    float distanceWallLeft = playerData.position.x / screenWidth;
    float distanceWallRight = (screenWidth - playerData.position.x) / screenWidth;
    float velocity = playerData.speed / 10.0f;
    float isLookingRight = playerData.lookingRight ? 1.0f : 0.0f;
    float hp = playerData.health / 100.0f;
    float isAttacking = playerData.isAttacking ? 1.0f : 0.0f;
    float canAttack = playerData.attackingDone ? 1.0f : 0.0f;

    Vector2 swordHitBox = (playerData.lookingRight) ? Vector2({playerData.position.x+3, playerData.position.y+1}) : Vector2({playerData.position.x-3, playerData.position.y+1});
    GoblinData nearestGoblinData = goblins.getNearestGoblinData(playerData.position, swordHitBox);
    if (nearestGoblinData.isEmpty) return "idle";
    float nearestTargetDistanceX = (playerData.position.x - nearestGoblinData.position.x)/screenWidth;
    float nearestTargetDistanceY = (playerData.position.y - nearestGoblinData.position.y)/screenHeight;
    float maxDistance = std::sqrt(std::pow(screenWidth, 2) + std::pow(screenHeight, 2));
    float nearestTargetDistance = nearestGoblinData.distance/maxDistance;
    float nearestTargetVelocity = nearestGoblinData.speed / 10.0f;
    float targetLookingRight = nearestGoblinData.lookingRight ? 1.0f : 0.0f;
    float isTargetAttacking = nearestGoblinData.isAttacking ? 1.0f : 0.0f;
    float isTargetInRange = nearestGoblinData.isInRange ? 1.0f : 0.0f;
    float targetHealth = nearestGoblinData.health / 100.0f;

    std::vector<float> gameStateData = {
                                        distanceWallUp, distanceWallDown, distanceWallLeft, distanceWallRight,
                                        velocity, isLookingRight, hp,
                                        isAttacking, canAttack, nearestTargetDistanceX, nearestTargetDistanceY, nearestTargetDistance,
                                        nearestTargetVelocity, targetLookingRight, isTargetAttacking, isTargetInRange, targetHealth
                                        };
    std::vector<std::pair<std::string, float>> moves = model.forward(gameStateData);
    for (int i = 0; i < moves.size(); i++) {
        std::cout << "move: " << moves[i].first << " probability: " << moves[i].second << '\n';
    }

    if (!moves.empty()) {
        // Check if the previous movement command failed to change position (blocked by wall/obstacle)
        bool isStuck = (!lastAIMove.empty() && lastAIMove != "attack" && lastAIMove != "idle" &&
                        std::abs(playerData.position.x - lastAIPos.x) < 0.001f &&
                        std::abs(playerData.position.y - lastAIPos.y) < 0.001f);

        std::string chosenAction = "";

        if (isStuck) {
            // Zero out the blocked direction and sum remaining probabilities
            float remainingSum = 0.0f;
            for (auto& m : moves) {
                if (m.first == lastAIMove) {
                    m.second = 0.0f;
                }
                remainingSum += m.second;
            }

            // Sample probabilistically from the remaining valid moves
            if (remainingSum > 0.0f) {
                float r = (static_cast<float>(std::rand()) / RAND_MAX) * remainingSum;
                float cumulative = 0.0f;
                for (const auto& m : moves) {
                    cumulative += m.second;
                    if (r <= cumulative && m.second > 0.0f) {
                        chosenAction = m.first;
                        break;
                    }
                }
            }
        }

        // Normal argmax path (when not stuck, or if sampling fallback didn't trigger)
        if (chosenAction.empty()) {
            auto bestMoveIt = std::max_element(
                moves.begin(), moves.end(),
                [](const auto& a, const auto& b) {
                    return a.second < b.second;
                }
            );
            chosenAction = bestMoveIt->first;
        }

        // Save position & chosen action for the next frame's stuck check
        lastAIPos = playerData.position;
        lastAIMove = chosenAction;

        std::cout << chosenAction << '\n';
        return chosenAction;
    }

    return "";
}

void Game::recordInput(std::string output) {
    float distanceWallUp = 0.0f;
    float distanceWallDown = 0.0f;
    float distanceWallLeft = 0.0f;
    float distanceWallRight = 0.0f;
    float velocity = 0.0f;
    float isLookingRight = 0.0f;
    float hp = 0.0f;
    float isAttacking = 0.0f;
    float canAttack = 0.0f;
    float nearestTargetDistanceX = 0.0f;
    float nearestTargetDistanceY = 0.0f;
    float nearestTargetVelocity = 0.0f;
    float targetLookingRight = 0.0f;
    float isTargetAttacking = 0.0f;
    float isTargetInRange = 0.0f;
    float targetHealth = 0.0f;

    float screenWidth = (float)std::ceil(GetScreenWidth()/32.0f);
    float screenHeight = (float)std::ceil(GetScreenHeight()/32.0f);
    PlayerData playerData = player.getPlayerData();
    distanceWallUp = playerData.position.y/screenHeight;
    distanceWallDown = (screenHeight - playerData.position.y) / screenHeight;
    distanceWallLeft = playerData.position.x / screenWidth;
    distanceWallRight = (screenWidth - playerData.position.x) / screenWidth;
    velocity = playerData.speed / 10.0f;
    isLookingRight = playerData.lookingRight ? 1.0f : 0.0f;
    hp = playerData.health / 100.0f;
    isAttacking = playerData.isAttacking ? 1.0f : 0.0f;
    canAttack = playerData.attackingDone ? 1.0f : 0.0f;

    Vector2 swordHitBox = (playerData.lookingRight) ? Vector2({playerData.position.x+3, playerData.position.y+1}) : Vector2({playerData.position.x-3, playerData.position.y+1});
    GoblinData nearestGoblinData = goblins.getNearestGoblinData(playerData.position, swordHitBox);
    if (!nearestGoblinData.isInRange && output == "attack") return;
    if (nearestGoblinData.isEmpty) return;
    nearestTargetDistanceX = (playerData.position.x - nearestGoblinData.position.x)/screenWidth;
    nearestTargetDistanceY = (playerData.position.y - nearestGoblinData.position.y)/screenHeight;
    float maxDistance = std::sqrt(std::pow(screenWidth, 2) + std::pow(screenHeight, 2));
    float nearestTargetDistance = nearestGoblinData.distance/maxDistance;
    nearestTargetVelocity = nearestGoblinData.speed / 10.0f;
    targetLookingRight = nearestGoblinData.lookingRight ? 1.0f : 0.0f;
    isTargetAttacking = nearestGoblinData.isAttacking ? 1.0f : 0.0f;
    isTargetInRange = nearestGoblinData.isInRange ? 1.0f : 0.0f;
    targetHealth = nearestGoblinData.health / 100.0f;

    std::vector<float> gameStateData = {
                                        distanceWallUp, distanceWallDown, distanceWallLeft, distanceWallRight,
                                        velocity, isLookingRight, hp,
                                        isAttacking, canAttack, nearestTargetDistanceX, nearestTargetDistanceY, nearestTargetDistance,
                                        nearestTargetVelocity, targetLookingRight, isTargetAttacking, isTargetInRange, targetHealth
                                        };
    for (int i = 0; i < gameStateData.size(); i++) {
        std::cout << gameStateData[i] << " ";
    }
    std::cout << '\n';
    int copies = (level > levelThreshold) ? 3 : 1;
    for (int i = 0; i < copies; i++) {
        inputRegistry.addInput(gameStateData, output);
    }
}
