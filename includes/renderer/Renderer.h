#pragma once
#include <vector>
#include <memory>
#include <raylib.h>
#include "../component/Component.h"
#include "../map/Map.h"

class Renderer {
private:
    std::vector<std::unique_ptr<Component>> components;
public:
    Map *mapptr = nullptr;
    void addComponent(std::unique_ptr<Component> component);
    void setMap(Map *map);
    std::string getComponentClicked(Vector2 mouseClickPosition);
    void drawComponents(int frameNumber);
    void setPosition(std::string id, Vector2 position);
    void setDimension(std::string id, Vector2 dimension);
    void setTexture(std::string id, std::vector<Texture2D>* newTextures);
    void setVisibility(std::string id, bool newVisibility);
    Vector2 getPosition(std::string id);
    Vector2 getDimension(std::string id);
    bool isComponentClicked(std::string id, Vector2 mousePosition);
};