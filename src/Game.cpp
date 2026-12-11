#include <raylib.h>
#include <memory>
#include <iostream>
#include "../includes/screen/MainMenu.h"
#include "../includes/screen/GameMap.h"
#include "../includes/screen/Lobby.h"
#include "../includes/Game.h"
#include "../includes/utilities/TextureHandler.h"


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

void Game::update(int frameNumber) {
    if (!startGame)
        showMainMenu(frameNumber);
    else {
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

        bool playerAtEnd = CheckCollisionRecs(playerRec, exitRec);
        if (playerAtEnd && goblins.getCount() == 0) {
            level++;
            map.setBlockPathStart(map.getBlockPathEnd());
            player.setPosition(map.getBlockPathStart());
            player.refreshStamina();
            goblins.changeCount(2+std::ceil(level*0.5));
            goblins.clearGoblins();
            map.addDarkness(20);
        }
        if (IsKeyPressed(KEY_SPACE)) {
            goblins.takeDamage(player.attack(frameNumber));
        }
        player.takeDamage(goblins.attack(player.getPosition()));
        goblins.updatePlayerPosition(player.getPosition());
        gameMapRenderer.drawComponents(frameNumber);
        goblins.update(frameNumber);
        player.update(frameNumber);
    }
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