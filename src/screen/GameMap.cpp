#include "../../includes/screen/GameMap.h"
#include "../../includes/map/Map.h"
#include "../../includes/component/Picture.h"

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
    GameMapRenderer->toggleVisibility("popup");
}