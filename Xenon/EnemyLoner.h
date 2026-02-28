#pragma once

#include "Actor.h"

// loner
class EnemyLoner : public Actor
{
public:
    EnemyLoner(float xPixels, float yPixels);
    ~EnemyLoner() override;

    static int getAliveCount();

    void beginPlay() override;
    void update(float deltaTime) override;
    void onCollisionBegin(Actor* other) override;

private:
    float vx = 140.0f;
    float fireTimer = 0.0f;

    static int sAliveCount;
};
