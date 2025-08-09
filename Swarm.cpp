#ifndef SWARM_H
#define SWARM_H

#include "Swarm.h"

namespace myScreen{

Swarm::Swarm(): _timepassed(0)
{
    p_Particles = new Particle[PARTICLES];
}

Swarm::~Swarm()
{
    delete [] p_Particles;
}

void Swarm::update(int tick)
{
    int interval = tick - _timepassed;
    for(int i=0;i< PARTICLES; i++)
    {
        p_Particles[i].update(interval);
    }
    _timepassed = tick;
}
}/* namespace myScreen*/
#endif // SWARM_H