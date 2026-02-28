#pragma once

#include "Actor.h"

//enemy projecile
class EnemyBullet : public Actor
{
public:
    EnemyBullet(float xPixels, float yPixels);
    ~EnemyBullet() override;

    void beginPlay() override;
    void update(float deltaTime) override;
    void onCollisionBegin(Actor* other) override;

private:
    float speed = 350.0f;
    float lifeTime = 5.0f;
};
