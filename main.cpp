#include <raylib.h>
#include "includes/Game.h"
#include <stdint.h>
#include <memory>
#include "includes/utilities/TextureHandler.h"
#include "includes/utilities/TextureAsset.h"

//g++ -std=c++17 -g *.cpp $(find src -name '*.cpp') -o bin/game -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
//g++ -std=c++17 -O3 -DNDEBUG -s *.cpp $(find src -name '*.cpp') -o bin/theapprentice -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
//g++ -std=c++17 -O3 -DNDEBUG -s *.cpp $(find src -name '*.cpp') -o bin/theapprentice.exe -lraylib -lopengl32 -lgdi32 -lwinmm


const int screenWidth = 0;
const int screenHeight = 0;
const int fps = 60;
const Color bgcolor = {0, 0, 0, 255};

void addAssets(TextureHandler &textureHandler);

int main() {
    InitWindow(screenWidth, screenHeight, "The Apprentice");
    InitAudioDevice();
    SetTargetFPS(fps);
    TextureHandler textureHandler;
    addAssets(textureHandler);
    TextureHandler *textureHandlerPtr = &textureHandler;
    Game game(textureHandlerPtr);
    game.init();
    uint64_t frameCount = 0;
    while(!WindowShouldClose() && !game.shouldClose) {
        frameCount++;
        BeginDrawing();
        ClearBackground(bgcolor);
        game.update(frameCount);
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

void addAssets(TextureHandler &textureHandler) {
    textureHandler.addTexture(std::make_unique<TextureAsset>("mainMenuBg", 5, "assets/bg/mainmenu/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("graySelector", 1, "assets/component/graySelector/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("redSelector", 1, "assets/component/redSelector/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("popup", 1, "assets/component/popup/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("mainMenuLogo", 1, "assets/logo/mainmenu/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("mapTileset", 1, "assets/map/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("idle", 1, "assets/character/idle/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("running", 1, "assets/character/running/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("attacking", 1, "assets/character/attack/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("entityIdle", 1, "assets/character/entity_idle/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("entityRunning", 1, "assets/character/entity_running/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("entityAttacking", 1, "assets/character/entity_attack/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("goblinRunning", 1, "assets/goblin/running/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("goblinHurt", 1, "assets/goblin/hurt/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("goblinDead", 1, "assets/goblin/dead/"));
    textureHandler.addTexture(std::make_unique<TextureAsset>("goblinAttacking", 1, "assets/goblin/attack/"));
}
