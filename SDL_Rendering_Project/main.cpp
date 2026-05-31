#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <algorithm>
#include <cmath>
#include <string>

static std::string BuildPath(const char *basePath, const char *relativePath)
{
    std::string fullPath = basePath ? basePath : "";
    fullPath += relativePath;
    return fullPath;
}

static SDL_Texture *LoadTexture(SDL_Renderer *renderer, const std::string &path)
{
    SDL_Texture *texture = IMG_LoadTexture(renderer, path.c_str());
    if (!texture)
    {
        SDL_Log("Failed to load texture '%s': %s", path.c_str(), SDL_GetError());
    }
    return texture;
}

static SDL_FRect FitTextureInside(SDL_Texture *texture, SDL_FRect bounds, float padding)
{
    float textureWidth = 0.0f;
    float textureHeight = 0.0f;
    SDL_GetTextureSize(texture, &textureWidth, &textureHeight);

    bounds.x += padding;
    bounds.y += padding;
    bounds.w -= padding * 2.0f;
    bounds.h -= padding * 2.0f;

    if (bounds.w <= 0.0f || bounds.h <= 0.0f || textureWidth <= 0.0f || textureHeight <= 0.0f)
    {
        return bounds;
    }

    const float sourceAspect = textureWidth / textureHeight;
    const float targetAspect = bounds.w / bounds.h;

    SDL_FRect result = {};
    if (sourceAspect > targetAspect)
    {
        result.w = bounds.w;
        result.h = bounds.w / sourceAspect;
    }
    else
    {
        result.h = bounds.h;
        result.w = bounds.h * sourceAspect;
    }

    result.x = bounds.x + (bounds.w - result.w) * 0.5f;
    result.y = bounds.y + (bounds.h - result.h) * 0.5f;
    return result;
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    const int windowWidth = 960;
    const int windowHeight = 720;

    SDL_Window *window = SDL_CreateWindow("SDL Render Group 2 - CSC Stream 2", windowWidth, windowHeight, 0);
    if (!window)
    {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer)
    {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    const char *basePath = SDL_GetBasePath();
    const std::string assetsPath = BuildPath(basePath, "assets\\");

    SDL_Texture *wallTexture = LoadTexture(renderer, assetsPath + "wall.jpg");
    SDL_Texture *frameTexture = LoadTexture(renderer, assetsPath + "frame.png");
    SDL_Texture *imageTopLeft = LoadTexture(renderer, assetsPath + "Image_2_improved_csc.png");
    SDL_Texture *imageTopRight = LoadTexture(renderer, assetsPath + "Second_Image_csc.png");
    SDL_Texture *imageBottom = LoadTexture(renderer, assetsPath + "Third_Image_csc.png");

    SDL_free((void *)basePath);

    if (!wallTexture || !frameTexture || !imageTopLeft || !imageTopRight || !imageBottom)
    {
        SDL_DestroyTexture(wallTexture);
        SDL_DestroyTexture(frameTexture);
        SDL_DestroyTexture(imageTopLeft);
        SDL_DestroyTexture(imageTopRight);
        SDL_DestroyTexture(imageBottom);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Event event;
    bool running = true;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
            {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderTexture(renderer, wallTexture, nullptr, nullptr);

        const SDL_FRect topLeftFrame = {40.0f, 170.0f, 380.0f, 230.0f};
        const SDL_FRect topRightFrame = {540.0f, 170.0f, 380.0f, 230.0f};
        const SDL_FRect bottomFrame = {290.0f, 445.0f, 380.0f, 230.0f};
        const float framePadding = 18.0f;

        SDL_FRect topLeftImage = FitTextureInside(imageTopLeft, topLeftFrame, framePadding);
        SDL_FRect topRightImage = FitTextureInside(imageTopRight, topRightFrame, framePadding);
        SDL_FRect bottomImage = FitTextureInside(imageBottom, bottomFrame, framePadding);

        SDL_RenderTexture(renderer, frameTexture, nullptr, &topLeftFrame);
        SDL_RenderTexture(renderer, imageTopLeft, nullptr, &topLeftImage);

        SDL_RenderTexture(renderer, frameTexture, nullptr, &topRightFrame);
        SDL_RenderTexture(renderer, imageTopRight, nullptr, &topRightImage);

        SDL_RenderTexture(renderer, frameTexture, nullptr, &bottomFrame);
        SDL_RenderTexture(renderer, imageBottom, nullptr, &bottomImage);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(wallTexture);
    SDL_DestroyTexture(frameTexture);
    SDL_DestroyTexture(imageTopLeft);
    SDL_DestroyTexture(imageTopRight);
    SDL_DestroyTexture(imageBottom);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
