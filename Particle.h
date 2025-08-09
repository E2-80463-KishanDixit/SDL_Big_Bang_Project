namespace myScreen
{
    class Particle
    {
        public:

            Particle();
            virtual ~Particle();

            double p_x;
            double p_y;
            //======================================
            double p_speedX;
            double p_speedY;
            //======================================
            double p_Speed;
            double p_Directiono;
            void update(int interval);
    };
}/* namespace myScreen*/