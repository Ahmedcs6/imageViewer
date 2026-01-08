#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <iostream>
#define SCREEN_WIDTH 1366
#define SCREEN_HEIGHT 768
int main(int argc, const char* argv[])
{
    if (argc != 2)
    {
        std::cout << "please pass just one img\n";
        return 1;
    }
    if (SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << SDL_GetError() << std::endl;
        return 1;
    }
    if (!(IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG) & (IMG_INIT_JPG | IMG_INIT_PNG)))
    {
        std::cerr << IMG_GetError() << std::endl;
        return 1;
    }
    SDL_Surface* img = IMG_Load(argv[1]);
    if (!img)
    {
        std::cerr << "Failed to load image: " << IMG_GetError() << std::endl;
        return 1;
    }
    int imgWidth = img->w;
    int imgHeight = img->h;
    int winWidth = imgWidth;
    int winHeight = imgHeight;
    SDL_Window* window =
        SDL_CreateWindow("Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, winWidth,
                         winHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, img);
    SDL_FreeSurface(img);
    SDL_Rect dest = {0, 0, imgWidth, imgHeight};
    SDL_RendererInfo info;
    SDL_GetRendererInfo(renderer, &info);
    std::cout << "Renderer backend: " << info.name << std::endl;
    bool running = true;
    int rw, rh;
    SDL_Event e;
    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = false;
            if (e.type == SDL_KEYDOWN)
            {
                SDL_Keycode key = e.key.keysym.sym;
                if (key == SDLK_q)
                {
                    running = 0;
                }
            }
        }
        SDL_GetRendererOutputSize(renderer, &rw, &rh);
        dest.x = (rw - imgWidth) / 2;
        dest.y = (rh - imgHeight) / 2;
        SDL_SetRenderDrawColor(renderer, 0x22, 0x22, 0x22, 255);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, &dest);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
