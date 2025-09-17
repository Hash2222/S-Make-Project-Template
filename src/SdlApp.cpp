#include <S_Make_Project_Template/SdlApp.hpp>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

SdlApp::SdlApp(const std::string& title, int width, int height)
    : window(nullptr), renderer(nullptr), isRunning(false), font(nullptr)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: "
                  << SDL_GetError() << std::endl;
        return;
    }

    if (TTF_Init() == -1) {
        std::cerr << "TTF could not initialize! TTF_Error: "
                  << TTF_GetError() << std::endl;
        return;
    }

    window = SDL_CreateWindow(title.c_str(),
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width, height,
                              SDL_WINDOW_SHOWN);

    if (!window) {
        std::cerr << "Window could not be created! SDL_Error: "
                  << SDL_GetError() << std::endl;
        return;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Renderer could not be created! SDL_Error: "
                  << SDL_GetError() << std::endl;
        return;
    }

    font = TTF_OpenFont("./assets/fonts/arial.ttf", 64);
    if (!font) {
        std::cerr << "Failed to load font! TTF_Error: " << TTF_GetError() << std::endl;
        return;
    }

    isRunning = true;
}

SdlApp::~SdlApp() {
    if (font) TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}

SDL_Texture* SdlApp::createTextTexture(const std::string& text, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), color);
    if (!surface) {
        std::cerr << "Unable to create surface! TTF_Error: " << TTF_GetError() << std::endl;
        return nullptr;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture) {
        std::cerr << "Unable to create texture! SDL_Error: " << SDL_GetError() << std::endl;
    }
    return texture;
}

void SdlApp::run() {
    SDL_Event e;
    SDL_Color white = {255, 255, 255, 255};
    SDL_Texture* textTexture = createTextTexture("Hello World!", white);

    if (!textTexture) return;

    int texW = 0, texH = 0;
    SDL_QueryTexture(textTexture, nullptr, nullptr, &texW, &texH);

    while (isRunning) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                isRunning = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_Rect dstRect;
        dstRect.w = texW;
        dstRect.h = texH;
        dstRect.x = (800 - texW) / 2; // center horizontally
        dstRect.y = (600 - texH) / 2; // center vertically

        SDL_RenderCopy(renderer, textTexture, nullptr, &dstRect);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(textTexture);
}