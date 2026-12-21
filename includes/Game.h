#pragma once
#include "renderer/Renderer.h"
#include "utilities/TextureHandler.h"
#include "map/Map.h"
#include "player/Player.h"
#include "entity/Goblin.h"
#include "model/InputRegistry.h"
#include "model/Model.h"

class Game {
private:
    bool startGame = false;
    TextureHandler *textureHandlerPtr;
    Renderer mainMenuRenderer;
    Renderer gameMapRenderer;
    Renderer lobbyRenderer;
    Map map;
    Map lobbyMap;
    Player player;
    Goblin goblins;
    int level = 1;
    std::string cachedAIMove = "";
    InputRegistry inputRegistry = InputRegistry(
        {"up", "down", "left", "right",
        "up_left", "up_right", "down_left", "down_right",
        "attack", "idle"},
        {1000, 1000, 750, 750, 1000, 1000, 1000, 1000, 1500, 500}
    );
    NeuralNetworkModel model = NeuralNetworkModel(
                                                    0.001,
                                                    17, 
                                                    {64, 64}, 
                                                    {"up", "down", "left", "right",
                                                    "up_left", "up_right", "down_left", "down_right",
                                                    "attack", "idle"}
                                                );
    Vector2 lastAIPos = { -1.0f, -1.0f };
    std::string lastAIMove = "";
    int levelThreshold = 10;
    int playerTakeOverFrameCounter = 0;
    bool isPlayerAtEnd();
    bool isLevelOver = false;
    bool isTraining = false;
    int currentEpoch = 0;
    int maxEpochs = 25;
    float epochLossSum = 0.0f;
    float displayLoss = 0.0f;
    size_t samplesProcessedInEpoch = 0;
    void advanceLevel();
    void drawTrainingProgress();
    void train();
    std::vector<std::vector<float>> gameStateData;
    bool captureGameStateData(std::string action);
    std::string flipOutputHorizontal(const std::string& out);
    std::string flipOutputVertical(const std::string& out);
    int points = 0;
    bool isGameOver = false;
    void drawGameOver();
    void resetGame();
    Music bgm;
    Sound attackSound;
    
public:
    Game(TextureHandler* handler) : 
    textureHandlerPtr(handler), 
    map("map", textureHandlerPtr->getTexture("mapTileset"), Vector2({0, 6})), 
    lobbyMap("lobbyMap", textureHandlerPtr->getTexture("mapTileset"), Vector2 ({0,5})),
    player(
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
    ),
    goblins(3, {64, 64}, {
        {"running", textureHandlerPtr->getTexture("goblinRunning")},
        {"hurt", textureHandlerPtr->getTexture("goblinHurt")},
        {"dead", textureHandlerPtr->getTexture("goblinDead")},
        {"attacking", textureHandlerPtr->getTexture("goblinAttacking")}
    }
    ) {}
    bool shouldClose = false;
    void showMainMenu(int frameNumber);
    void update(int frameNumber);
    void init();
    std::string getInput();
    void recordInput(std::string output);
};