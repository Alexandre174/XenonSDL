#include "SpriteSheet.h"

#include <algorithm>

bool SpriteSheet::load(SDL_Renderer* renderer, const std::string& filePath, int frameW, int frameH, bool enableColorKey) //load the sprisheet from .bmp
{
    if (!mTexture.loadFromBMP(renderer, filePath, enableColorKey))
        return false;

    mFrameW = (frameW > 0) ? frameW : mTexture.getWidth();
    mFrameH = (frameH > 0) ? frameH : mTexture.getHeight();

    mColumns = 0;
    mRows = 0;

    if (mFrameW <= 0 || mFrameH <= 0)
        return false;

    mColumns = mTexture.getWidth() / mFrameW;
    mRows = mTexture.getHeight() / mFrameH;

    return mColumns > 0 && mRows > 0;
}

void SpriteSheet::renderFrame(SDL_Renderer* renderer, int frameIndex, float x, float y, float scale) const
{
    renderFrame(renderer, frameIndex, x, y, scale, scale);
}

void SpriteSheet::renderFrame(SDL_Renderer* renderer, int frameIndex, float x, float y, float scaleX, float scaleY) const //draws specific frame
{
    if (!renderer || !mTexture.isValid() || mColumns <= 0 || mRows <= 0)
        return;

    const int maxFrames = mColumns * mRows;
    if (maxFrames <= 0)
        return;

    // Wrap into valid range.
    frameIndex %= maxFrames;
    if (frameIndex < 0)
        frameIndex += maxFrames;

    const int col = frameIndex % mColumns;
    const int row = frameIndex / mColumns;

    SDL_FRect src{};
    src.x = static_cast<float>(col * mFrameW);
    src.y = static_cast<float>(row * mFrameH);
    src.w = static_cast<float>(mFrameW);
    src.h = static_cast<float>(mFrameH);

    SDL_FRect dst{};
    dst.x = x;
    dst.y = y;
    dst.w = static_cast<float>(mFrameW) * scaleX;
    dst.h = static_cast<float>(mFrameH) * scaleY;

    mTexture.render(renderer, &src, &dst);
}
