#include "EnemyBullet.h"

#include "CollisionLayers.h"
#include "Level.h"


EnemyBullet::EnemyBullet(float xPixels, float yPixels)
{
    setTag(Tag::EnemyProjectile);
    setPosition(xPixels, yPixels);
}

EnemyBullet::~EnemyBullet() = default;

void EnemyBullet::beginPlay()
{
    // set spritesheet
    loadSpriteSheet("graphics/EnWeap6.bmp", 16, 16, true);
    setSpriteScale(1.0f);
    addRowClip("fly", 0, 0, 8, 18.0f, true);
    playClip("fly");

    // set physics and colider
    createDynamicBody(true);
    addBoxCollider(8.0f, 8.0f, false, 1.0f,
                   CollisionLayers::EnemyProjectile,
                   CollisionLayers::Player | CollisionLayers::PlayerProjectile,
                   true);

    setLinearVelocityPixels(0.0f, speed);
}

void EnemyBullet::update(float deltaTime)
{
    Actor::update(deltaTime);

    lifeTime -= deltaTime;
    if (lifeTime <= 0.0f)
        destroy();
}

void EnemyBullet::onCollisionBegin(Actor* other)
{
    (void)other;
    destroy();
}
