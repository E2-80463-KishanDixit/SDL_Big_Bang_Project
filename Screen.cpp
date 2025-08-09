#ifndef SCREEN_H
#define SCREEN_H

#include "Screen.h"
namespace myScreen{

Screen::Screen() : _window(NULL), _renderer(NULL), _texture(NULL),_buffer(NULL)
{
}

Screen::~Screen() {}

bool Screen::init()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        return false;
    }
    // Code to show window
    // SIGNATURE: SDL_Window *SDL_CreateWindow(const char *title, int x, int y, int w, int h, Uint32 flags)
    _window = SDL_CreateWindow("Fire Explosion", 100, 100, WINDOW_WIDTH, WINDOW_HIGHT, SDL_WINDOW_SHOWN);
    if (!_window)
    {
        SDL_Quit();
        return false;
    }

    // Render, Texture and Buffer
    // SIGNATURE: SDL_Renderer *SDL_CreateRenderer(SDL_Window *window, int index, Uint32 flags)
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (_renderer == NULL)
    {
        SDL_DestroyWindow(_window);
        SDL_Quit();
        return false;
    }
    _texture = SDL_CreateTexture(_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, WINDOW_WIDTH, WINDOW_HIGHT);
    if (_texture == NULL)
    {
        // SIGNATURE: SDL_Texture *SDL_CreateTexture(SDL_Renderer *renderer, Uint32 format, int access, int w, int h)
        //  cerr << "SDL_CreateTexture Error " << SDL_GetError() << endl;
        SDL_DestroyRenderer(_renderer);
        SDL_DestroyWindow(_window);
        SDL_Quit();
        return false;
    }
    

    _buffer = new Uint32[WINDOW_WIDTH * WINDOW_HIGHT];
    memset(_buffer, 0, WINDOW_WIDTH * WINDOW_HIGHT * sizeof(Uint32));

    return true;
}

void Screen::setPixel(int x, int y, Uint8 red, Uint8 green, Uint8 blue)
{
    // let's Create color HEX code from RGB val 0xAlphaRedGreenBlue ===> 0xFFFFFF;
    if (x <= 0 || x >= WINDOW_WIDTH || y<=0 || y>= WINDOW_HIGHT)
    {
        return;
    }
    Uint32 color =0;

    color += red;
    color <<= 8;
    color += green;
    color <<= 8;
    color += blue;
    color <<= 8;
    color += 0xFF;

     _buffer[(y*WINDOW_WIDTH) + x] = color;
}

bool Screen::processEvent()
{
    SDL_Event event;
    // do something with pixels
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            return false;
        }
    }
    return true;
}

void Screen::update()
{
    // SIGNATURE: int SDL_UpdateTexture(SDL_Texture *texture, const SDL_Rect *rect, const void *pixels, int pitch)
    SDL_UpdateTexture(_texture, NULL, _buffer, WINDOW_WIDTH * sizeof(Uint32));
    // SIGNATURe: int SDL_RenderClear(SDL_Renderer *renderer)
    SDL_RenderClear(_renderer);
    // SIGNATURE: int SDL_RenderCopy(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *srcrect, const SDL_Rect *dstrect)
    SDL_RenderCopy(_renderer, _texture, NULL, NULL);
    // SIGNATURE: void SDL_RenderPresent(SDL_Renderer *renderer)
    SDL_RenderPresent(_renderer);
}

void Screen::close()
{
    delete []_buffer;
    SDL_DestroyTexture(_texture);
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}

void Screen::clear()
{
    memset(_buffer, 0, WINDOW_WIDTH * WINDOW_HIGHT * sizeof(Uint32));
}

}/* namespace myScreen*/
#endif // SCREEN_H