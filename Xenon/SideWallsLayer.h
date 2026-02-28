#pragma once

#include <string>
#include <vector>

class Level;
class Actor;
class Texture;

// side walls
class SideWallsLayer
{
public:
    bool init(Level* inLevel, const std::string& blocksBmpPath);

    void setSourceRect(int x, int y, int w, int h);

    void setScale(float s) { scale = (s <= 0.0f) ? 1.0f : s; }
    void setSpeed(float pixelsPerSecond) { speed = pixelsPerSecond; }
    void setEdgeInset(float pixels) { edgeInset = pixels; }

    void reset() { scrollY = 0.0f; }

    void update(float dt);

    bool isValid() const { return blocks != nullptr; }

private:
    struct TilePattern
    {
        int sx = 0;
        int sy = 0;

        bool top = false;
        bool right = false;
        bool bottom = false;
        bool left = false;

        bool drawable = true;
        bool flipH = false;
    };

    static constexpr int kWallCols = 3;
    static constexpr int kTileSize = 32; // size of the tiles

    Level* level = nullptr;
    Texture* blocks = nullptr;
    std::string blocksPath;

    int srcX = 0;
    int srcY = 0;
    int srcW = 0;
    int srcH = 0;

    int chunkRows = 64;

    std::vector<TilePattern> tilesLeft;
    std::vector<TilePattern> tilesRight;
    std::vector<int> gridLeft;
    std::vector<int> gridRight;

    std::vector<Actor*> leftActors;
    std::vector<Actor*> rightActors;

    void rebuildWFC();
    void rebuildActors();
    void applySprites();

    float scale = 2.0f;
    float speed = 90.0f;
    float scrollY = 0.0f;
    float edgeInset = 0.0f;
};
