#include "XenonLevel.h"

#include "EnemyLoner.h"
#include "EnemyRusher.h"

#include "CollisionLayers.h"

#include <iostream>
#include <algorithm>

#include "Random.h"


void XenonLevel::onBeginPlay()
{
    createWorldBounds(32.0f, CollisionLayers::World, CollisionLayers::All);

    if (getRenderer())
    {
        setBackground("graphics/galaxy2.bmp", false);

        if (!sideWalls.init(this, "graphics/Blocks.bmp"))
        {
            std::cout << "[XenonLevel] Failed to load Blocks.bmp side walls. Continuing without them.\n";
        }
        else
        {
            sideWalls.setSourceRect(128, 1536, 64, 64);
            sideWalls.setScale(2.0f);
            sideWalls.setSpeed(worldScrollSpeed);
            sideWalls.setEdgeInset(1.0f);
        }
    }
}

void XenonLevel::onUpdate(float deltaTime)
{
    sideWalls.setSpeed(worldScrollSpeed);
    sideWalls.update(deltaTime);

    //Enemy spawner
    lonerSpawnTimer -= deltaTime;
    rusherSpawnTimer -= deltaTime;

    if (lonerSpawnTimer <= 0.0f)
    {
        if (EnemyLoner::getAliveCount() >= 6)
        {
            lonerSpawnTimer = 0.5f;
        }
        else
        {
        const int w = getViewportWidth();
        const int span = std::max(1, w - 128);
        const float x = 64.0f + static_cast<float>(GERand::rangeInt(0, span - 1));


        const float y = 32.0f;
        spawnActor<EnemyLoner>(x, y);

        lonerSpawnTimer = 2.5f;
        }
    }

    if (rusherSpawnTimer <= 0.0f)
    {
        const int w = getViewportWidth();
        const int span = std::max(1, w - 128);
        const float x = 64.0f + static_cast<float>(GERand::rangeInt(0, span - 1));

        const float y = -64.0f;
        spawnActor<EnemyRusher>(x, y);

        rusherSpawnTimer = 1.4f;
    }

}