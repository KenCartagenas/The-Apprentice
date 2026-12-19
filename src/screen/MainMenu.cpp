#include <raylib.h>
#include "../../includes/screen/MainMenu.h"
#include "../../includes/component/Button.h"
#include "../../includes/component/Background.h"
#include "../../includes/component/Picture.h"

void MainMenu::initScreen() {

    float screenX = (float)GetScreenWidth();
    float screenY = (float)GetScreenHeight();
    float buttonWidth = (screenX*0.4 > 400.0f) ? 400.0f : screenX*0.3;
    float buttonHeight = (screenY*0.15 > 85.0f) ? 85.0f : screenY*0.10;
    float gap = ((screenY*0.6) - (buttonHeight*3))/4;
    float buttonX = screenX/2 - buttonWidth/2;
    float buttonY = screenY*0.4;
    float logoRatio = 628.0f/318.0f;
    float logoHeight = (screenY*0.45)-20;
    float logoWidth= logoHeight*logoRatio;

    mainMenuRenderer->addComponent(std::make_unique<Background>("mainMenuBg", 
                                                                textureHandler->getTexture("mainMenuBg")
                                                            ));
    mainMenuRenderer->addComponent(std::make_unique<Picture>("mainMenuLogo", 
                                                            textureHandler->getTexture("mainMenuLogo"), 
                                                            (screenX/2-logoWidth/2), 10, 
                                                            logoWidth, logoHeight
                                                        ));
    mainMenuRenderer->addComponent(std::make_unique<Picture>("loadGameSelector",
                                                            textureHandler->getTexture("redSelector"),
                                                            buttonX,buttonY+gap,
                                                            buttonWidth,buttonHeight
                                                        ));
    mainMenuRenderer->addComponent(std::make_unique<Picture>("startGameSelector",
                                                            textureHandler->getTexture("redSelector"),
                                                            buttonX,buttonY+(buttonHeight+(2*gap)),
                                                            buttonWidth,buttonHeight
                                                        ));
    mainMenuRenderer->addComponent(std::make_unique<Picture>("exitGameSelector",
                                                            textureHandler->getTexture("redSelector"),
                                                            buttonX,buttonY+(buttonHeight*2+(3*gap)),
                                                            buttonWidth,buttonHeight
                                                        ));
    mainMenuRenderer->addComponent(std::make_unique<Button>("loadbtn", 
                                                            "Load Game", 
                                                            buttonX,buttonY+gap,
                                                            buttonWidth,buttonHeight,
                                                            0.5, 
                                                            Color({0,0,0,0}),
                                                            WHITE
                                                        ));
    mainMenuRenderer->addComponent(std::make_unique<Button>("startbtn", 
                                                            "Start Game", 
                                                            buttonX,buttonY+(buttonHeight+(2*gap)),
                                                            buttonWidth,buttonHeight,
                                                            0.5, 
                                                            Color({0,0,0,0}),
                                                            WHITE
                                                        ));
    mainMenuRenderer->addComponent(std::make_unique<Button>("exitbtn", 
                                                            "Exit Game", 
                                                            buttonX,buttonY+(buttonHeight*2+(3*gap)),
                                                            buttonWidth,buttonHeight,
                                                            0.5, 
                                                            Color({0,0,0,0}),
                                                            WHITE
                                                        ));
}