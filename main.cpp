#include <SDL2/SDL.h>
#include <iostream>
#include <math.h>
#include "Screen.h"
#include "Swarm.h"

using namespace myScreen;
using namespace std;

// TODO: BOXBLUR EFFECT IS REMAINING   ===> LEAERN SOME ALGOS  

int main(void)
{
    Screen screen;
    // INIT THE SDL
    if (screen.init() == false)
    {
        cerr << "SDL_Init Error" << SDL_GetError() << endl;
    }

    Swarm swarm;
    // GAME LOOP
    while (true)
    {
        int tick = SDL_GetTicks();
        unsigned char red = (unsigned char)((1+sin(tick * 0.001)) * 128);
        unsigned char green = (unsigned char)((1+cos(tick * 0.002)) * 128);
        unsigned char yellow = (unsigned char)((1+sin(tick * 0.003)) * 128);
        
        //remove to blur scree impementatin
        // screen.clear();

        swarm.update(tick);

        Particle * particles = swarm.getParticles();

        for(int i=0; i< Swarm::PARTICLES; i++)
        {
            Particle particle = particles[i];
            int x = (particle.p_x +1)* Screen::WINDOW_WIDTH/2;
            int y = (particle.p_y +1)* Screen::WINDOW_HIGHT/2;
            screen.setPixel(x, y, red, green, yellow);
        }

        // UPDATE/ Drow the screen
        screen.update();

        if (screen.processEvent() == false)
        {
            break;
        }
    }
    // RELEASE RESOURCES
    screen.close();

    return 0;
}
