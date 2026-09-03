//
// Created by asoft on 9/17/25.
//

#ifndef S_MAKE_PROJECT_TEMPLATE_SDLAPP_HPP
#define S_MAKE_PROJECT_TEMPLATE_SDLAPP_HPP


#ifndef SDLAPP_H
#define SDLAPP_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

class SdlApp {
public:
    SdlApp(const std::string& title, int width, int height);
    ~SdlApp();

    void run();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool isRunning;

    TTF_Font* font;
    SDL_Texture* createTextTexture(const std::string& text, SDL_Color color);
};

#endif


#endif //S_MAKE_PROJECT_TEMPLATE_SDLAPP_HPP