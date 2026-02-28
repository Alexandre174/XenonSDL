#pragma once

#include <cstdint>

// Box2D collision category bits used by Xenon gameplay.
namespace CollisionLayers
{
    constexpr uint64_t Player           = 1ull << 0;
    constexpr uint64_t PlayerProjectile = 1ull << 1;
    constexpr uint64_t Enemy            = 1ull << 2;
    constexpr uint64_t EnemyProjectile  = 1ull << 3;
    constexpr uint64_t World            = 1ull << 4;

    constexpr uint64_t All              = 0xFFFFFFFFFFFFFFFFull;
}
