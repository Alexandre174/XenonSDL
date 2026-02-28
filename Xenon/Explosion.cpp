#include "Explosion.h"

#include <vector>

Explosion::Explosion(float xPixels, float yPixels, float inScale)
{
    setTag(Tag::Effect);
    setPosition(xPixels, yPixels);
    scale = inScale;
}

void Explosion::beginPlay()
{
    loadSpriteSheet("graphics/explode64.bmp", 64, 64, true);
    setSpriteScale(scale);

    // Play all frames once
    std::vector<int> frames;
    frames.reserve(10);
    for (int i = 0; i < 10; ++i)
        frames.push_back(i);

    addClipFrames("boom", frames, 30.0f, false);
    playClip("boom", true);
}

void Explosion::update(float deltaTime)
{
    Actor::update(deltaTime);

    // Destroy after the animation finishes
    if (isAnimationFinished())
        destroy();
}
