#include "EnemyRusher.h"

#include "CollisionLayers.h"
#include "Explosion.h"
#include "Level.h"


EnemyRusher::EnemyRusher(float xPixels, float yPixels)
{
    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);
}

EnemyRusher::~EnemyRusher() = default;

void EnemyRusher::beginPlay()
{

    loadSpriteSheet("graphics/rusher.bmp", 64, 32, true);
    addRowClip("fly", 0, 0, 24, 10.0f, true);
    playClip("fly");

    createDynamicBody(true);
    addBoxCollider(32.0f, 16.0f, false, 1.0f,
                   CollisionLayers::Enemy,
                   CollisionLayers::Player | CollisionLayers::PlayerProjectile,
                   true);

    setLinearVelocityPixels(0.0f, vy);
}

void EnemyRusher::update(float deltaTime)
{
    Actor::update(deltaTime);

    setLinearVelocityPixels(0.0f, vy);

    if (Level* lvl = getLevel())
    {
        if (getY() > lvl->getViewportHeight() + 100.0f)
            destroy();
    }
}

void EnemyRusher::onCollisionBegin(Actor* other)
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
