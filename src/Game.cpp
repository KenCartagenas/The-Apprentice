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
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePosition = GetMousePosition();
        if (mainMenuRenderer.isComponentClicked("loadbtn", mousePosition)) startGame = true;
        else if (mainMenuRenderer.isComponentClicked("startbtn", mousePosition)) startGame = true;
        else if (mainMenuRenderer.isComponentClicked("exitbtn", mousePosition)) {
            shouldClose = true;
            UnloadMusicStream(bgm);
            UnloadSound(attackSound);
        }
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
    if (level > levelThreshold)
        player.setIsControllable(false);
    map.setBlockPathStart(map.getBlockPathEnd());
    player.setPosition(map.getBlockPathStart());
    player.refreshStamina();
    goblins.changeCount(2 + std::ceil(level * 0.5));
    goblins.clearGoblins();
    float pitch = (1.0f - (static_cast<float>(level)*0.05f) < 0.1f) ? 0.1f : 1.0f - (static_cast<float>(level)*0.05f); 
    SetMusicPitch(bgm, pitch);
    map.addDarkness(20);

    gameMapRenderer.setVisibility("popup", false);
}

void Game::drawTrainingProgress() {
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
    const char *statusText = "Soul transfer in progress... :)";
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
                         ? static_cast<float>(samplesProcessedInEpoch + (inputRegistry.size() * currentEpoch)) / static_cast<float>(inputRegistry.size() * maxEpochs)
                         : 0.0f;

    DrawRectangleRec({barX, barY, barW, barH}, DARKGRAY);
    DrawRectangleRec({barX, barY, barW * progress, barH}, GREEN);
    DrawRectangleLinesEx({barX, barY, barW, barH}, 1.5f, RAYWHITE);
}

void Game::train() {
    double startTime = GetTime();
    const double timeBudget = 0.008;
    const int batchSize = 32;

    while (isTraining && (GetTime() - startTime) < timeBudget) {
        std::vector<std::vector<float>> batchInputs;
        std::vector<std::string> batchOutputs;
        batchInputs.reserve(batchSize);
        batchOutputs.reserve(batchSize);

        bool endOfEpoch = false;

        for (int i = 0; i < batchSize; i++) {
            std::string output = inputRegistry.getRecentExpectedOutput();
            if (!output.empty()) {
                batchInputs.push_back(inputRegistry.getRecentInput());
                batchOutputs.push_back(output);
                inputRegistry.incrementLastAccessedIndex();
            } else {
                endOfEpoch = true;
                break;
            }
        }

        if (!batchInputs.empty()) {
            float avgBatchLoss = model.trainBatch(batchInputs, batchOutputs);
            epochLossSum += avgBatchLoss * static_cast<float>(batchInputs.size());
            samplesProcessedInEpoch += batchInputs.size();
        }

        if (endOfEpoch) {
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
}

void Game::update(int frameNumber) {
    UpdateMusicStream(bgm);
    if (!startGame) {
        showMainMenu(frameNumber);
        return;
    }
    gameMapRenderer.drawComponents(frameNumber);
    if (isGameOver) {
        gameMapRenderer.setVisibility("popup", true);
        drawGameOver();
        return;
    }
    if (isTraining) {
        train();
        gameMapRenderer.drawComponents(frameNumber);
        if (isTraining) {
            drawTrainingProgress();
        }
        return;
    }
    bool playerAtEnd = isPlayerAtEnd();
    if (playerAtEnd && goblins.getCount() == 0) {
        gameMapRenderer.setVisibility("popup", true);
        player.setPosition({-100.0f, -100.0f});
        if (inputRegistry.size() > 0 && level == levelThreshold) {
            //if (level == entityLevelThreshold) maxEpochs = 10;
            isTraining = true;
            currentEpoch = 0;
            epochLossSum = 0.0f;
            displayLoss = 0.0f;
            samplesProcessedInEpoch = 0;
            inputRegistry.shuffle();
            inputRegistry.resetLastAccessedIndex();
            gameMapRenderer.drawComponents(frameNumber);
            return;
        }
        else {
            advanceLevel();
        }
    }
    goblins.setNearestGoblinIndex(player.getPlayerData().position);

    if (IsKeyPressed(KEY_SPACE) && (level <= levelThreshold || player.getControlMana() > 0.0f)) {
        if(player.getIsAttackingDone()) {
            PlaySound(attackSound);
            recordInput("attack");
            goblins.takeDamage(player.attack(frameNumber));
        }
    }
    else if (frameNumber % 3 == 0 && level <= levelThreshold) {
        bool up = IsKeyDown(KEY_W), down = IsKeyDown(KEY_S);
        bool left = IsKeyDown(KEY_A), right = IsKeyDown(KEY_D);
        if (up && left)
            recordInput("up_left");
        else if (up && right)
            recordInput("up_right");
        else if (down && left)
            recordInput("down_left");
        else if (down && right)
            recordInput("down_right");
        else if (up)
            recordInput("up");
        else if (down)
            recordInput("down");
        else if (left)
            recordInput("left");
        else if (right)
            recordInput("right");
        else if (frameNumber % 15 == 0)
            recordInput("idle");
    }

    bool pastThreshold = level > levelThreshold;
    bool noGoblinsLeft = goblins.getCount() == 0;

    goblins.setSharpEye(player.getSharpEye());
    player.takeDamage(goblins.attack(player.getPosition()));
    goblins.updatePlayerPosition(player.getPosition());
    goblins.update(frameNumber);

    bool isPlayerMoving = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) ||
                          IsKeyDown(KEY_S) || IsKeyDown(KEY_D);

    bool takingOver = pastThreshold && (noGoblinsLeft || (isPlayerMoving && player.getControlMana() > 0.0f));

    if (!pastThreshold || takingOver) {
        bool isManualTakeover = takingOver && !noGoblinsLeft;

        if (isManualTakeover) {
            player.setIsControllable(true);
            playerTakeOverFrameCounter = frameNumber;
            if (frameNumber % 6 == 0) {
                player.reduceControlMana(static_cast<float>(level) / levelThreshold);
            }
        } else {
            player.setIsControllable(true);
        }
        player.update(frameNumber);
        cachedAIMove.clear();
        lastAIMove.clear();

        if (isManualTakeover) {
            player.setIsControllable(false);
        }
    } else if (frameNumber - playerTakeOverFrameCounter >= 5) {
        if (frameNumber % 3 == 0 || cachedAIMove.empty() || cachedAIMove == "attack") {
            cachedAIMove = getInput();
        }
        if (cachedAIMove == "attack") {
            goblins.takeDamage(player.attack(frameNumber));
        }
        player.getMove(cachedAIMove, frameNumber);
    }
    points = goblins.getScore();
    if (player.getHealth() == 0) isGameOver = true;
    std::string levelstr = "Level: " + std::to_string(level);
    const char* levelchar = levelstr.c_str();
    int size = MeasureText(levelchar, 30);
    DrawText(levelchar, (GetScreenWidth()-size)/2, 10, 30, BLACK);

    std::string pointsstr = std::to_string(points);
    const char* pointschar = pointsstr.c_str();
    int sizePoints = MeasureText(pointschar, 30);
    DrawText(pointschar, GetScreenWidth()-sizePoints-20, 10, 30, WHITE);
}

bool Game::isPlayerAtEnd() {
    Vector2 end = map.getBlockPathEnd();
    Vector2 pos = player.getPosition();
    Rectangle playerRec = {pos.x, pos.y, 2.0f, 2.0f};
    bool isHorizontalEdge = (end.y == 0 || end.y == std::ceil(GetScreenHeight() / 32.0f) - 1);
    Rectangle exitRec = {
        end.x,
        end.y,
        isHorizontalEdge ? 3.0f : 1.0f,
        isHorizontalEdge ? 1.0f : 3.0f};
    return CheckCollisionRecs(playerRec, exitRec);
}

void Game::init() {
    Renderer *mainMenuRendererPtr = &mainMenuRenderer;
    Renderer *gameMapRendererPtr = &gameMapRenderer;
    Renderer *lobbyRendererPtr = &lobbyRenderer;
    MainMenu mainMenu(mainMenuRendererPtr, textureHandlerPtr);
    GameMap gameMap(gameMapRendererPtr, textureHandlerPtr);
    Lobby lobby(lobbyRendererPtr, textureHandlerPtr);
    Map *mapptr = &map;
    Map *lobbyMapptr = &lobbyMap;
    mainMenu.initScreen();
    gameMap.initScreen(mapptr);
    lobby.initScreen(lobbyMapptr);
    attackSound = LoadSound("assets/audio/slam.mp3");
    bgm = LoadMusicStream("assets/music/pixel2.ogg");
    PlayMusicStream(bgm);
    SetMusicVolume(bgm, 0.8f);
}

bool Game::captureGameStateData(std::string action) {
    gameStateData.clear();
    float screenWidth = (float)std::ceil(GetScreenWidth() / 32.0f);
    float screenHeight = (float)std::ceil(GetScreenHeight() / 32.0f);
    PlayerData playerData = player.getPlayerData();
    float distanceWallUp = playerData.position.y / screenHeight;
    float distanceWallDown = (screenHeight - playerData.position.y) / screenHeight;
    float distanceWallLeft = playerData.position.x / screenWidth;
    float distanceWallRight = (screenWidth - playerData.position.x) / screenWidth;
    float isLookingRight = playerData.lookingRight ? 1.0f : 0.0f;
    float hp = playerData.health / 100.0f;
    float isAttacking = playerData.isAttacking ? 1.0f : 0.0f;
    float canAttack = playerData.attackingDone ? 1.0f : 0.0f;
    Vector2 swordHitBox = (playerData.lookingRight) ? Vector2({playerData.position.x + 3, playerData.position.y + 1}) : Vector2({playerData.position.x - 3, playerData.position.y + 1});
    GoblinData nearestGoblinData = goblins.getNearestGoblinData(swordHitBox);
    if (nearestGoblinData.isEmpty)
        return false;
    float nearestTargetDistanceX = (playerData.position.x - nearestGoblinData.position.x) / screenWidth;
    float nearestTargetDistanceY = (playerData.position.y - nearestGoblinData.position.y) / screenHeight;
    float maxDistance = std::sqrt(std::pow(screenWidth, 2) + std::pow(screenHeight, 2));
    float nearestTargetDistance = nearestGoblinData.distance / maxDistance;
    float nearestTargetVelocity = nearestGoblinData.speed / 10.0f;
    float targetLookingRight = nearestGoblinData.lookingRight ? 1.0f : 0.0f;
    float isTargetAttacking = nearestGoblinData.isAttacking ? 1.0f : 0.0f;
    float isTargetInRange = nearestGoblinData.isInRange ? 1.0f : 0.0f;
    float targetHealth = nearestGoblinData.health / 100.0f;
    float isFacingGoblin = ((playerData.lookingRight && !nearestGoblinData.lookingRight && playerData.position.x < nearestGoblinData.position.x) ||
                            (!playerData.lookingRight && nearestGoblinData.lookingRight && playerData.position.x > nearestGoblinData.position.x));
    std::vector<float> tempGameStateData = {
        distanceWallUp, distanceWallDown, distanceWallLeft, distanceWallRight,
        isLookingRight, hp, isAttacking, canAttack, nearestTargetDistanceX, nearestTargetDistanceY, nearestTargetDistance,
        nearestTargetVelocity, targetLookingRight, isTargetAttacking, isTargetInRange, targetHealth, isFacingGoblin};
    gameStateData.push_back(tempGameStateData);
    if (action == "record") {
        std::vector<float> newGameStateData = tempGameStateData;
        float tempVar = 0.0f;
        tempVar = newGameStateData[2];
        newGameStateData[2] = newGameStateData[3];
        newGameStateData[3] = tempVar;
        newGameStateData[4] = 1.0f - newGameStateData[5];
        newGameStateData[8] = -newGameStateData[8];
        newGameStateData[12] = 1.0f - newGameStateData[12];
        gameStateData.push_back(newGameStateData);

        newGameStateData = tempGameStateData;
        tempVar = newGameStateData[0];
        newGameStateData[0] = newGameStateData[1];
        newGameStateData[1] = tempVar;
        newGameStateData[9] = -newGameStateData[9];
        gameStateData.push_back(newGameStateData);

        tempVar = newGameStateData[2];
        newGameStateData[2] = newGameStateData[3];
        newGameStateData[3] = tempVar;
        newGameStateData[4] = 1.0f - newGameStateData[4];
        newGameStateData[8] = -newGameStateData[8];
        newGameStateData[12] = 1.0f - newGameStateData[12];
        gameStateData.push_back(newGameStateData);
    }
    return true;
}

std::string Game::getInput() {
    if(!captureGameStateData("get")) return "idle";
    std::vector<std::pair<std::string, float>> moves;
    if(gameStateData.size() > 0) moves = model.forward(gameStateData[0]);
    else return "idle";
    PlayerData playerData = player.getPlayerData();
    if (!moves.empty()) {
        bool isStuck = (!lastAIMove.empty() && lastAIMove != "attack" &&
                        std::abs(playerData.position.x - lastAIPos.x) < 0.001f &&
                        std::abs(playerData.position.y - lastAIPos.y) < 0.001f);
        std::string chosenAction = "";
        if (isStuck) {
            float remainingSum = 0.0f;
            for (auto &m : moves) {
                if (m.first == lastAIMove || m.first == "idle") {
                    m.second = 0.0f;
                }
                remainingSum += m.second;
            }

            if (remainingSum > 0.0f) {
                float r = (static_cast<float>(std::rand()) / RAND_MAX) * remainingSum;
                float cumulative = 0.0f;
                for (const auto &m : moves) {
                    cumulative += m.second;
                    if (r <= cumulative && m.second > 0.0f) {
                        chosenAction = m.first;
                        break;
                    }
                }
            }
        }
        if (chosenAction.empty()) {
            auto bestMoveIt = std::max_element(
                moves.begin(), moves.end(),
                [](const auto &a, const auto &b)
                {
                    return a.second < b.second;
                });
            chosenAction = bestMoveIt->first;
        }
        lastAIPos = playerData.position;
        lastAIMove = chosenAction;
        return chosenAction;
    }
    return "";
}

void Game::recordInput(std::string output) {
    if(!captureGameStateData("record")) return;
    std::string outH = flipOutputHorizontal(output);
    std::string outV = flipOutputVertical(output);
    std::string outHV = flipOutputVertical(outH);
    inputRegistry.addInput(gameStateData[0], output);
    inputRegistry.addInput(gameStateData[1], outH);
    inputRegistry.addInput(gameStateData[2], outV);
    inputRegistry.addInput(gameStateData[3], outHV);
}

std::string Game::flipOutputHorizontal(const std::string& out) {
    if(out == "left") return "right";
    if(out == "right") return "left";
    if(out == "up_left") return "up_right";
    if(out == "up_right") return "up_left";
    if(out == "down_left") return "down_right";
    if(out == "down_right") return "down_left";
    return out;
}

std::string Game::flipOutputVertical(const std::string& out) {
    if(out == "up") return "down";
    if(out == "down") return "up";
    if(out == "up_left") return "down_left";
    if(out == "down_left") return "up_left";
    if(out == "up_right") return "down_right";
    if(out == "down_right") return "up_right";
    return out;
}

void Game::drawGameOver() {
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());
    float aspect = screenW / screenH;
    float popupH = screenH * 0.5f;
    float popupW = popupH * aspect;
    float popupX = (screenW - popupW) * 0.5f;
    float popupY = (screenH - popupH) * 0.5f;

    int fontSize = std::max(12, static_cast<int>(popupH* 0.18f));
    const char *statusText = "Restart?";
    int textW = MeasureText(statusText, fontSize);
    DrawText(statusText,
             static_cast<int>(popupX + (popupW - textW) * 0.5f),
             static_cast<int>(popupY + popupH * 0.18f),
             fontSize, BLACK);
    gameMapRenderer.setVisibility("yesbtn", true);
    gameMapRenderer.setVisibility("nobtn", true);
    Vector2 mousePos = GetMousePosition();
    if (gameMapRenderer.isComponentClicked("nobtn", mousePos)) {
        shouldClose = true;
        UnloadMusicStream(bgm);
        UnloadSound(attackSound);
    }
    if (gameMapRenderer.isComponentClicked("yesbtn", mousePos))  resetGame();
}

void Game::resetGame() {
    isGameOver = false;
    player = Player(
        {0, 5}, 
        {32, 32}, 
        {
            {"idle", textureHandlerPtr->getTexture("idle")},
            {"running", textureHandlerPtr->getTexture("running")},
            {"attacking", textureHandlerPtr->getTexture("attacking")},
            {"entity_idle", textureHandlerPtr->getTexture("entityIdle")},
            {"entity_running", textureHandlerPtr->getTexture("entityRunning")},
            {"entity_attacking", textureHandlerPtr->getTexture("entityAttacking")},
        }
    );
    goblins = Goblin(3, {64, 64}, {
        {"running", textureHandlerPtr->getTexture("goblinRunning")},
        {"hurt", textureHandlerPtr->getTexture("goblinHurt")},
        {"dead", textureHandlerPtr->getTexture("goblinDead")},
        {"attacking", textureHandlerPtr->getTexture("goblinAttacking")}
    });
    inputRegistry = InputRegistry(
        {"up", "down", "left", "right",
        "up_left", "up_right", "down_left", "down_right",
        "attack", "idle"},
        {1000, 1000, 750, 750, 1000, 1000, 1000, 1000, 1500, 500}
    );
    model = NeuralNetworkModel(
                                0.001,
                                17, 
                                {64, 64}, 
                                {"up", "down", "left", "right",
                                "up_left", "up_right", "down_left", "down_right",
                                "attack", "idle"}
                             );
    level = 1;
    cachedAIMove = "";
    lastAIMove = "";
    playerTakeOverFrameCounter = 0;
    isLevelOver = false;
    isTraining = false;
    currentEpoch = 0;
    epochLossSum = 0.0f;
    displayLoss = 0.0f;
    samplesProcessedInEpoch = 0;
    gameStateData.clear();
    points = 0;
    gameMapRenderer.setVisibility("yesbtn", false);
    gameMapRenderer.setVisibility("nobtn", false);
    gameMapRenderer.setVisibility("popup", false);
    map.addDarkness(-255.0f);
}
