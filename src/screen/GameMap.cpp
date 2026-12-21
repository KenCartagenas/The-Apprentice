#include "../../includes/screen/GameMap.h"
#include "../../includes/map/Map.h"
#include "../../includes/component/Picture.h"
#include "../../includes/component/Button.h"

void GameMap::initScreen(Map *mapptr) {
    GameMapRenderer->setMap(mapptr);

    float screenWidth = GetScreenWidth();
    float screenHeight = GetScreenHeight();
    float height = screenHeight*0.5;
    float width = height*(screenWidth/screenHeight);
    float posx = (screenWidth/2.0f) - (width/2.0f);
    float posy = (screenHeight/2.0f) - (height/2.0f);

    GameMapRenderer->addComponent(std::make_unique<Picture>("popup",
                                                    textureHandler->getTexture("popup"),
                                                    posx, posy, width, height));
    float buttonWidth = width*0.25;
    float buttonHeight = height*0.15;

    GameMapRenderer->addComponent(std::make_unique<Button>("yesbtn", "YES", ((screenWidth/2.0f)-buttonWidth)-10, posy+(height*0.5), buttonWidth, buttonHeight, 8, GREEN, BLACK));
    GameMapRenderer->addComponent(std::make_unique<Button>("nobtn", "QUIT", (screenWidth/2.0f)+10, posy+(height*0.5), buttonWidth, buttonHeight, 8, RED, BLACK));
    GameMapRenderer->setVisibility("yesbtn", false);
    GameMapRenderer->setVisibility("nobtn", false);
    GameMapRenderer->setVisibility("popup", false);
}