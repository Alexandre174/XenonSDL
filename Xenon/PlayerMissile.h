#pragma once

#include "Actor.h"

// Player projectile
class PlayerMissile : public Actor
{
public:
    PlayerMissile(float xPixels, float yPixels);

    void beginPlay() override;
    void update(float deltaTime) override;
    void onCollisionBegin(Actor* other) override;

private:
    float w = 16.0f;
    float h = 16.0f;

    float speed = 800.0f;      // pixels/sec (up)
    float lifeTime = 3.0f;     // seconds

};
