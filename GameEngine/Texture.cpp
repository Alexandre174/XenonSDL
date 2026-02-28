#include "Texture.h"

#include <SDL3/SDL_filesystem.h>

#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

namespace
{
    bool FileExists(const std::string& path)
    {
        std::ifstream f(path.c_str(), std::ios::binary);
        return f.good();
    }

    std::string JoinPath(const std::string& a, const std::string& b)
    {
        if (a.empty()) return b;
        if (b.empty()) return a;


        const char last = a.back();
        if (last == '/' || last == '\\')
            return a + b;

        return a + "/" + b;
    }

    std::string ResolveAssetPath(const std::string& filePath)
    {
        if (FileExists(filePath))
            return filePath;

        const char* base = SDL_GetBasePath();
        if (!base)
            return filePath;

        const std::string basePath = base;

        const std::vector<std::string> prefixes = {
            basePath,
            JoinPath(basePath, "../"),
            JoinPath(basePath, "../../"),
            JoinPath(basePath, "../../../"),
            JoinPath(basePath, "../../../../"),
        };

        for (const auto& p : prefixes)
        {
            const auto candidate = JoinPath(p, filePath);
            if (FileExists(candidate))
                return candidate;
        }

        return filePath;
    }


    void ApplyMagentaTransparency(SDL_Surface* surface, int tolerance = 20) // aplyes transparent background
    {
        if (!surface || !surface->pixels)
            return;

        const SDL_PixelFormatDetails* fmt = SDL_GetPixelFormatDetails(surface->format);
        if (!fmt)
            return;

        const bool locked = SDL_LockSurface(surface);
        if (!locked)
            return;

        auto* base = static_cast<Uint8*>(surface->pixels);

        for (int y = 0; y < surface->h; ++y)
        {
            auto* row = reinterpret_cast<Uint32*>(base + y * surface->pitch);

            for (int x = 0; x < surface->w; ++x)
            {
                Uint8 r = 0, g = 0, b = 0, a = 255;
                SDL_GetRGBA(row[x], fmt, nullptr, &r, &g, &b, &a);

                const bool magentaish =
                    (r >= 255 - tolerance) &&
                    (b >= 255 - tolerance) &&
                    (g <= tolerance);

                if (magentaish)
                {
                    row[x] = SDL_MapRGBA(fmt, nullptr, 0, 0, 0, 0);
                }
            }
        }

        SDL_UnlockSurface(surface);
    }
}

Texture::~Texture()
{
    destroy();
}

Texture::Texture(Texture&& other) noexcept
{
    *this = std::move(other);
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other)
    {
        destroy();
        mTexture = other.mTexture;
        mWidth = other.mWidth;
        mHeight = other.mHeight;

        other.mTexture = nullptr;
        other.mWidth = 0;
        other.mHeight = 0;
    }
    return *this;
}

bool Texture::loadFromBMP(SDL_Renderer* renderer, const std::string& filePath, bool enableColorKey) //load from bmp file
{
    destroy();

    if (!renderer)
    {
        std::cerr << "Texture::loadFromBMP: renderer is null\n";
        return false;
    }

    const std::string resolvedPath = ResolveAssetPath(filePath);

    SDL_Surface* loaded = SDL_LoadBMP(resolvedPath.c_str());
    if (!loaded)
    {
        std::cerr << "SDL_LoadBMP failed for '" << resolvedPath << "': " << SDL_GetError() << "\n";
        return false;
    }


    SDL_Surface* surface = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(loaded);
    loaded = nullptr;

    if (!surface)
    {
        std::cerr << "SDL_ConvertSurface failed for '" << resolvedPath << "': " << SDL_GetError() << "\n";
        return false;
    }

    if (enableColorKey)
    {
        ApplyMagentaTransparency(surface, 22);
    }

    mWidth = surface->w;
    mHeight = surface->h;

    mTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    if (!mTexture)
    {
        std::cerr << "SDL_CreateTextureFromSurface failed: " << SDL_GetError() << "\n";
        mWidth = 0;
        mHeight = 0;
        return false;
    }

    SDL_SetTextureBlendMode(mTexture, SDL_BLENDMODE_BLEND);

    SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);

    return true;
}

void Texture::destroy()
{
    if (mTexture)
    {
        SDL_DestroyTexture(mTexture);
        mTexture = nullptr;
    }
    mWidth = 0;
    mHeight = 0;
}

bool Texture::render(SDL_Renderer* renderer, const SDL_FRect* srcRect, const SDL_FRect* dstRect) const
{
    if (!renderer || !mTexture)
        return false;

    return SDL_RenderTexture(renderer, mTexture, srcRect, dstRect);
}

bool Texture::renderEx(SDL_Renderer* renderer,
                      const SDL_FRect* srcRect,
                      const SDL_FRect* dstRect,
                      double angle,
                      const SDL_FPoint* center,
                      SDL_FlipMode flip) const
{
    if (!renderer || !mTexture)
        return false;

    return SDL_RenderTextureRotated(renderer, mTexture, srcRect, dstRect, angle, center, flip);
}
