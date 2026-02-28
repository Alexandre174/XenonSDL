#pragma once

#include "Actor.h"

// explosion animation that destroys itself when done
class Explosion : public Actor
{
public:
    Explosion(float xPixels, float yPixels, float scale = 1.0f);

    void beginPlay() override;
    void update(float deltaTime) override;

private:
    float scale = 1.0f;
};
