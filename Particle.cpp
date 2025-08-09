#ifndef PARTICLE_H
#define PARTICLE_H

#include <random>
#include <math.h>
#include "Particle.h"

namespace myScreen{

Particle::Particle() : p_x(0),p_y(0)
{
    //===============================================
    // p_x =(double) ((2.0*rand())/RAND_MAX)-1;
    // p_y =(double) ((2.0*rand())/RAND_MAX)-1;

    // p_speedX = 0.001*(((2.0*rand())/RAND_MAX)-1);
    // p_speedY = 0.001*(((2.0*rand())/RAND_MAX)-1);
    //===============================================

    p_Speed =  (0.0001 * rand())/RAND_MAX;
    p_Directiono = (2* M_PI * rand())/RAND_MAX;


}

Particle::~Particle()
{
}

void Particle::update(int interval)
{
    p_speedX = p_Speed * cos(p_Directiono);
    p_speedY= p_Speed* sin(p_Directiono);

    p_x += p_speedX *interval;
    p_y += p_speedY * interval;
}

} /* namespace myScreen*/
#endif // PARTICLE_H