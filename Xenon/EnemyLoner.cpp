#include "EnemyLoner.h"

#include "CollisionLayers.h"
#include "EnemyBullet.h"
#include "Explosion.h"
#include "Level.h"

#include <cmath>

#include "Random.h"

int EnemyLoner::sAliveCount = 0;

int EnemyLoner::getAliveCount()
{
    return sAliveCount;
}

EnemyLoner::EnemyLoner(float xPixels, float yPixels)
{
    ++sAliveCount;

    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);

    vx = (GERand::rangeInt(0, 1) == 0) ? 140.0f : -140.0f;
    fireTimer = 1.0f + GERand::rangeFloat(0.0f, 1.0f);
}

EnemyLoner::~EnemyLoner()
{
    --sAliveCount;
}

void EnemyLoner::beginPlay()
{
    loadSpriteSheet("graphics/LonerA.bmp", 64, 64, true);
    addRowClip("idle", 0, 0, 16, 10.0f, true);
    playClip("idle");

    createDynamicBody(true);
    addBoxCollider(32.0f, 32.0f, false, 1.0f,
                   CollisionLayers::Enemy,
                   CollisionLayers::Player | CollisionLayers::PlayerProjectile | CollisionLayers::World,
                   true);

    setLinearVelocityPixels(vx, 0.0f);
}

void EnemyLoner::update(float deltaTime)
{
    Actor::update(deltaTime);

    Level* lvl = getLevel();
    if (!lvl)
        return;

    const float left = 32.0f;
    const float right = static_cast<float>(lvl->getViewportWidth()) - 64.0f - 32.0f;

    if (getX() < left)
        vx = std::abs(vx);
    else if (getX() > right)
        vx = -std::abs(vx);

    setLinearVelocityPixels(vx, 0.0f);

    // Fire occasionally
    fireTimer -= deltaTime;
    if (fireTimer <= 0.0f)
    {
        const float bx = getX() + 64.0f * 0.5f - 8.0f;
        const float by = getY() + 64.0f;
        lvl->spawnActor<EnemyBullet>(bx, by);

        fireTimer = 1.25f + GERand::rangeFloat(0.0f, 0.8f);
    }
}

void EnemyLoner::onCollisionBegin(Actor* other)
{
    if (!other)
        return;

    if (other->getTag() == Tag::PlayerProjectile)
    {
        if (Level* lvl = getLevel())
            lvl->spawnActor<Explosion>(getX(), getY());

        destroy();
    }
}
