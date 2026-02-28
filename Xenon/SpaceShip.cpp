#include "SpaceShip.h"

#include <algorithm>
#include <cmath>

#include "Input.h"
#include "Level.h"
#include "CollisionLayers.h"

#include "PlayerMissile.h"
#include "Explosion.h"

namespace
{
    float Deadzone(float v, float dz = 0.20f) { return (v > -dz && v < dz) ? 0.0f : v; }
    float Clamp(float v, float lo, float hi) { return (v < lo) ? lo : (v > hi) ? hi : v; }
}

void SpaceShip::beginPlay()
{
    setTag(Tag::Player);

    loadSpriteSheet("graphics/Ship1.bmp", 64, 64, true);

    // Sprite size in pixels
    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;

    setDrawSize(w, h);

    cols = std::max(1, spriteSheet.getColumns());
    centerCol = cols / 2;
    maxBankOffset = std::min(centerCol, (cols - 1) - centerCol);
    frameIndex = centerCol;
    setStaticFrame(frameIndex);

    setPosition(1280.0f * 0.5f - w * 0.5f, 720.0f * 0.75f - h * 0.5f);

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f, CollisionLayers::Player,
        CollisionLayers::World | CollisionLayers::Enemy | CollisionLayers::EnemyProjectile, true);
}

void SpaceShip::update(float dt)
{
    Actor::update(dt);
    Input& in = Input::Get();

    float dx = 0.0f;
    float dy = 0.0f;

    if (in.isKeyDown(Input::Key::A) || in.isKeyDown(Input::Key::Left))  dx -= 1.0f;
    if (in.isKeyDown(Input::Key::D) || in.isKeyDown(Input::Key::Right)) dx += 1.0f;
    if (in.isKeyDown(Input::Key::W) || in.isKeyDown(Input::Key::Up))    dy -= 1.0f;
    if (in.isKeyDown(Input::Key::S) || in.isKeyDown(Input::Key::Down))  dy += 1.0f;

    if (in.hasGamepad())
    {
        dx += Deadzone(in.getAxis(Input::PadAxis::LeftX));
        dy += Deadzone(in.getAxis(Input::PadAxis::LeftY));
    }

    const float lenSq = dx * dx + dy * dy;
    if (lenSq > 1.0f)
    {
        const float inv = 1.0f / std::sqrt(lenSq);
        dx *= inv;
        dy *= inv;
    }

    // frame based on sideways speed
    const float targetBank = Clamp(dx, -1.0f, 1.0f);
    const float k = std::min(1.0f, bankLerpSpeed * dt);
    bank += (targetBank - bank) * k;

    if (spriteSheet.isValid() && maxBankOffset > 0)
    {
        int col = centerCol + static_cast<int>(std::lround(bank * maxBankOffset));
        if (col < 0) col = 0;
        if (col > cols - 1) col = cols - 1;
        frameIndex = col;
        setStaticFrame(frameIndex);
    }

    setLinearVelocityPixels(dx * speed, dy * speed);

    shootTimer = std::max(0.0f, shootTimer - dt);
    invulnTimer = std::max(0.0f, invulnTimer - dt);

    bool fire = in.wasKeyPressed(Input::Key::Space);
    if (in.hasGamepad())
    {
        fire = fire || in.wasButtonPressed(Input::PadButton::RightShoulder);
        fire = fire || in.wasButtonPressed(Input::PadButton::South);
    }

    if (fire && shootTimer <= 0.0f)
    {
        if (Level* lvl = getLevel())
            lvl->spawnActor<PlayerMissile>(getX() + w * 0.5f - 8.0f, getY() - 16.0f);
        shootTimer = shootCooldown;
    }
}

void SpaceShip::onCollisionBegin(Actor* other) // respawn and start invulnerability timer
{
    if (!other || invulnTimer > 0.0f) return;
    const Tag t = other->getTag();
    if (t != Tag::Enemy && t != Tag::EnemyProjectile) return;

    if (Level* lvl = getLevel())
        lvl->spawnActor<Explosion>(getX(), getY(), 1.0f);

    teleportPixels(1280.0f * 0.5f - w * 0.5f, 720.0f * 0.75f - h * 0.5f, true);

    invulnTimer = 1.0f;
    startBlink(1.0f);
    if (t == Tag::EnemyProjectile) other->destroy();
}
