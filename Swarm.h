#include "Particle.h"

namespace myScreen
{
    class Swarm
    {
    public:

        const static int PARTICLES = 5000;

        Swarm();
        ~Swarm();
        Particle * getParticles()
        { 
            return p_Particles; 
        }

        void update(int tick);
    private :
        Particle *p_Particles;
        int _timepassed;
    };
}/* namespace myScreen*/