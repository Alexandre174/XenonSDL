#pragma once
#include "Level.h"

#include "SideWallsLayer.h"

class XenonLevel : public Level
{
public:
protected:
    void onBeginPlay() override;
    void onUpdate(float deltaTime) override;

private:
    SideWallsLayer sideWalls;
    float worldScrollSpeed = -90.0f; // pixels/sec  paralax base speed

    
    float lonerSpawnTimer = 0.0f;
    float rusherSpawnTimer = 0.0f;
};
