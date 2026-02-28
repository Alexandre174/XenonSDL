#include "SideWallsLayer.h"

#include "Level.h"
#include "Actor.h"

#include <cmath>
#include <cstdint>
#include <queue>
#include <random>
#include <utility>


namespace
{
    inline int Index2D(int x, int y, int w) { return y * w + x; }

    float wrapPositive(float value, float max) //wraps the scrolling walls so they loop
    {
        if (max <= 0.0f)
            return 0.0f;

        float v = std::fmod(value, max);
        if (v < 0.0f)
            v += max;
        return v;
    }

    inline int PopCount64(uint64_t v) // counts the number ofpossible tiles in a cell
    {

        return static_cast<int>(__popcnt64(v));
  
    }

    int PickRandomBit(uint64_t mask, std::mt19937& rng) // randomly picks a possible tile
    {
        const int count = PopCount64(mask);
        if (count <= 0)
            return -1;

        std::uniform_int_distribution<int> dist(0, count - 1);
        int pick = dist(rng);

        for (int i = 0; i < 64; ++i)
        {
            if (mask & (1ull << i))
            {
                if (pick == 0)
                    return i;
                --pick;
            }
        }
        return -1;
    }
}

bool SideWallsLayer::init(Level* inLevel, const std::string& blocksBmpPath) //initiates the paralax wall 
{
    level = inLevel;
    blocksPath = blocksBmpPath;

    if (!level)
        return false;

    blocks = level->loadTexture(blocksBmpPath, true);
    return blocks != nullptr;
}

void SideWallsLayer::setSourceRect(int x, int y, int w, int h) //sets the region of the blocks.bmp contains the wall tiles
{
    srcX = x;
    srcY = y;
    srcW = w;
    srcH = h;

    rebuildWFC();
}

void SideWallsLayer::update(float dt)
{
    if (!level || !blocks || srcW <= 0 || srcH <= 0)
        return;

    if (dt > 0.0f)
        scrollY += speed * dt;

    const float tileH = static_cast<float>(kTileSize) * scale;
    const float chunkH = static_cast<float>(chunkRows) * tileH;
    scrollY = wrapPositive(scrollY, chunkH);

    if (leftActors.empty() || rightActors.empty())
        rebuildActors();

    const int viewportW = level->getViewportWidth();
    const int viewportH = level->getViewportHeight();

    const float tileW = static_cast<float>(kTileSize) * scale;
    const float wallW = static_cast<float>(kWallCols) * tileW;

    const float startY = -scrollY;

    const float leftX0 = edgeInset;
    const float rightX0 = static_cast<float>(viewportW) - wallW - edgeInset;

    const int cellCount = kWallCols * chunkRows;
    for (int copy = 0; copy < 2; ++copy)
    {
        for (int row = 0; row < chunkRows; ++row)
        {
            const float y = startY + copy * chunkH + row * tileH;
            for (int col = 0; col < kWallCols; ++col)
            {
                const int cell = Index2D(col, row, kWallCols);
                const int idx = copy * cellCount + cell;

                if (idx >= 0 && idx < static_cast<int>(leftActors.size()))
                    leftActors[idx]->setPosition(leftX0 + col * tileW, y);

                if (idx >= 0 && idx < static_cast<int>(rightActors.size()))
                    rightActors[idx]->setPosition(rightX0 + col * tileW, y);
            }
        }
    }
}

void SideWallsLayer::rebuildActors() //spawns the tile actors
{
    if (!level || !blocks)
        return;

    const int cellCount = kWallCols * chunkRows;
    const int count = cellCount * 2;

    if (leftActors.empty())
    {
        leftActors.resize(count);
        for (int i = 0; i < count; ++i)
        {
            Actor* a = level->spawnActor<Actor>();
            a->setRenderLayer(-50);
            leftActors[i] = a;
        }
    }

    if (rightActors.empty())
    {
        rightActors.resize(count);
        for (int i = 0; i < count; ++i)
        {
            Actor* a = level->spawnActor<Actor>();
            a->setRenderLayer(-50);
            rightActors[i] = a;
        }
    }

    applySprites();

    // Place tiles right away
    update(0.0f);
}

void SideWallsLayer::applySprites() // sets the sprite for each actor
{
    if (!blocks)
        return;

    const float tileW = static_cast<float>(kTileSize) * scale;
    const float tileH = static_cast<float>(kTileSize) * scale;

    const int cellCount = kWallCols * chunkRows;
    const int count = cellCount * 2;

    for (int i = 0; i < count; ++i)
    {
        const int cell = i % cellCount;
        // left
        if (cell < static_cast<int>(gridLeft.size()) && i < static_cast<int>(leftActors.size()))
        {
            const int tid = gridLeft[cell];
            if (tid >= 0 && tid < static_cast<int>(tilesLeft.size()))
            {
                const auto& t = tilesLeft[tid];
                if (t.drawable)
                {
                    leftActors[i]->setSimpleSprite(blocks, t.sx, t.sy, kTileSize, kTileSize, t.flipH);
                    leftActors[i]->setDrawSize(tileW, tileH);
                }
                else
                {
                    leftActors[i]->clearSimpleSprite();
                }
            }
        }

        // right
        if (cell < static_cast<int>(gridRight.size()) && i < static_cast<int>(rightActors.size()))
        {
            const int tid = gridRight[cell];
            if (tid >= 0 && tid < static_cast<int>(tilesRight.size()))
            {
                const auto& t = tilesRight[tid];
                if (t.drawable)
                {
                    // whole right wall is mirrored, so default flip is true
                    const bool flip = t.flipH ? false : true;
                    rightActors[i]->setSimpleSprite(blocks, t.sx, t.sy, kTileSize, kTileSize, flip);
                    rightActors[i]->setDrawSize(tileW, tileH);
                }
                else
                {
                    rightActors[i]->clearSimpleSprite();
                }
            }
        }
    }
}

void SideWallsLayer::rebuildWFC()
{
    tilesLeft.clear();
    tilesRight.clear();
    gridLeft.clear();
    gridRight.clear();

    if (!level || blocksPath.empty() || srcW <= 0 || srcH <= 0)
        return;

    const int tilesX = srcW / kTileSize;
    const int tilesY = srcH / kTileSize;

    auto addTile = [&](int tx, int ty, bool top, bool right, bool bottom, bool left, bool drawable, bool flipH) //helper function to get the tiles
    {
        const int px = srcX + tx * kTileSize;
        const int py = srcY + ty * kTileSize;

        TilePattern t;
        t.sx = px;
        t.sy = py;
        t.top = top;
        t.right = right;
        t.bottom = bottom;
        t.left = left;
        t.drawable = drawable;
        t.flipH = flipH;
        tilesLeft.push_back(t);
    };

    // create the tiles  
    addTile(0, 0,        true, true, true, true,         true,   false); // tile index x/y , ( top right bottom left, true is stone false is air connections),  rendered, flipped
    addTile(0, 1,        true,  true, true, true,         true,   false);
    addTile(1, 1,        true, false, true, true,         true,   false);
    addTile(1, 0,       false, false, false, true,         true,   false);

    // empty air tile
    {
        TilePattern air;
        air.drawable = false;
        tilesLeft.push_back(air);
    }

    tilesRight.reserve(tilesLeft.size());
    for (const auto& t : tilesLeft)
    {
        TilePattern r = t;
        std::swap(r.left, r.right);
        tilesRight.push_back(r);
    }

    auto runWFC = [&](std::vector<int>& outGrid, const std::vector<TilePattern>& tileSet,
                      bool constrainInnerLeft, bool constrainInnerRight) -> bool
    {
        const int cols = kWallCols;
        const int rows = chunkRows;
        const int tileCount = static_cast<int>(tileSet.size());
        if (tileCount <= 0 || tileCount > 63)
            return false;

        auto compat = [&](int a, int b, int dir) -> bool
        {
            const TilePattern& A = tileSet[a];
            const TilePattern& B = tileSet[b];

            // 0=up, 1=right, 2=down, 3=left
            if (dir == 0) return A.top == B.bottom;
            if (dir == 1) return A.right == B.left;
            if (dir == 2) return A.bottom == B.top;
            return A.left == B.right;
        };

        const uint64_t all = (tileCount == 64) ? ~0ull : ((1ull << tileCount) - 1ull);
        std::vector<uint64_t> wave(cols * rows, all);

        //inner edge (3 tiles from screen) must be air on that side
        for (int y = 0; y < rows; ++y)
        {
            for (int x = 0; x < cols; ++x)
            {
                uint64_t m = wave[Index2D(x, y, cols)];
                if (constrainInnerRight && x == cols - 1)
                {
                    uint64_t keep = 0;
                    for (int t = 0; t < tileCount; ++t)
                        if (tileSet[t].right == false)
                            keep |= (1ull << t);
                    m &= keep;
                }

                if (constrainInnerLeft && x == 0)
                {
                    uint64_t keep = 0;
                    for (int t = 0; t < tileCount; ++t)
                        if (tileSet[t].left == false)
                            keep |= (1ull << t);
                    m &= keep;
                }

                wave[Index2D(x, y, cols)] = m;
            }
        }

        std::mt19937 rng(1337u);
        outGrid.assign(cols * rows, -1);

        auto lowestEntropyCell = [&]() -> int
        {
            int best = -1;
            int bestCount = 999999;

            for (int i = 0; i < cols * rows; ++i)
            {
                if (outGrid[i] != -1)
                    continue;

                const int c = PopCount64(wave[i]);
                if (c > 0 && c < bestCount)
                {
                    bestCount = c;
                    best = i;
                }
            }
            return best;
        };

        auto propagate = [&](int startIdx)
        {
            std::queue<int> q;
            q.push(startIdx);

            while (!q.empty())
            {
                const int idx = q.front();
                q.pop();

                const int x = idx % cols;
                const int y = idx / cols;

                const uint64_t srcMask = wave[idx];

                auto tryNeighbor = [&](int nx, int ny, int dir)
                {
                    if (nx < 0 || nx >= cols || ny < 0 || ny >= rows)
                        return;

                    const int nidx = Index2D(nx, ny, cols);
                    if (outGrid[nidx] != -1)
                        return;

                    uint64_t allowed = 0;
                    for (int a = 0; a < tileCount; ++a)
                    {
                        if ((srcMask & (1ull << a)) == 0)
                            continue;

                        for (int b = 0; b < tileCount; ++b)
                        {
                            if (compat(a, b, dir))
                                allowed |= (1ull << b);
                        }
                    }

                    const uint64_t before = wave[nidx];
                    const uint64_t after = before & allowed;
                    if (after != before)
                    {
                        wave[nidx] = after;
                        q.push(nidx);
                    }
                };

                tryNeighbor(x, y - 1, 0);
                tryNeighbor(x + 1, y, 1);
                tryNeighbor(x, y + 1, 2);
                tryNeighbor(x - 1, y, 3);
            }
        };

        for (;;)
        {
            const int cell = lowestEntropyCell();
            if (cell == -1)
                break;

            const int pick = PickRandomBit(wave[cell], rng);
            if (pick < 0)
                return false;

            outGrid[cell] = pick;
            wave[cell] = (1ull << pick);
            propagate(cell);
        }

        return true;
    };

    const bool okLeft = runWFC(gridLeft, tilesLeft, false, true);
    const bool okRight = runWFC(gridRight, tilesRight, true, false);

    if (!okLeft || !okRight)
    {
        gridLeft.clear();
        gridRight.clear();
    }

    rebuildActors();
}
