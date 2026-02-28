#pragma once
#include "Actor.h"

// Player ship 
class SpaceShip : public Actor
{
public:
    void beginPlay() override;
    void update(float deltaTime) override;

    void onCollisionBegin(Actor* other) override;

private:
    float speed = 350.0f; // pixels per second

    int frameIndex = 0;

    int cols = 1;
    int centerCol = 0;
    int maxBankOffset = 0;
    float bank = 0.0f;
    float bankLerpSpeed = 18.0f;

    // size used for movement bounds and collider
    float w = 40.0f;
    float h = 40.0f;

    float shootCooldown = 0.18f;
    float shootTimer = 0.0f;
    float invulnTimer = 0.0f;
};
