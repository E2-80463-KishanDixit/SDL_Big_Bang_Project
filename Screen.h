#include <SDL2/SDL.h>

namespace myScreen 
{
    class Screen 
    {
        public: 
            Screen();
            ~Screen();

            const static int WINDOW_HIGHT = 800;
            const static int WINDOW_WIDTH = 800;

            bool init();
            void setPixel(int x, int y, Uint8 red, Uint8 green, Uint8 blue);
            bool processEvent();
            void update();
            void close();
            void clear();
        private:
            SDL_Window * _window;
            SDL_Renderer *_renderer;
            SDL_Texture *_texture;
            Uint32 *_buffer;
    };
}// namespace myScreen