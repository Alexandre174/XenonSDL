#include "PlayerMissile.h"


#include "CollisionLayers.h"
#include "Explosion.h"
#include "Level.h"

PlayerMissile::PlayerMissile(float xPixels, float yPixels)
{
    setTag(Tag::PlayerProjectile);
    setPosition(xPixels, yPixels);
}

void PlayerMissile::beginPlay()
{
    loadSpriteSheet("graphics/missile.bmp", 16, 16, true);
    addRowClip("fly", 0, 0, 2, 24.0f, true);
    playClip("fly", true);

    // Sprite size in pixels
    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
        CollisionLayers::PlayerProjectile, CollisionLayers::Enemy, true);

    setLinearVelocityPixels(0.0f, -speed);
}

void PlayerMissile::update(float dt)
{
    lifeTime -= dt;

    setLinearVelocityPixels(0.0f, -speed);

    Actor::update(dt);

    if (lifeTime <= 0.0f)
        destroy();

    if (getY() + h < -32.0f)
        destroy();
}

void PlayerMissile::onCollisionBegin(Actor* other)
{
    if (!other) return;

    if (other->getTag() == Tag::Enemy)
    {
        if (Level* lvl = getLevel())
            lvl->spawnActor<Explosion>(getX(), getY(), 0.8f);
        destroy();
        other->destroy();
    }
}
