#ifndef INIT_SYSTEM
#define INIT_SYSTEM

#include <Arduino.h>
#include "Oled.hpp"

class Init_system
{
    public:

        Init_system(Oled& screen, int baud, int selectBtn, int confirmBtn);

        /**
         * @brief Start system
         */
        void begin();
        
    private:
        
        const int SERIAL_BAUD_R8;
        const int PIN_SELECT;
        const int PIN_CONFIRM;
        Oled& oled;

        /**
         * @brief Function to setup Serial communication
         * 
         * @param int baud : Serial monitor baud rate
         */
        void setupSerial(int baud);
};

#endif