#ifndef MENU_HPP
#define MENU_HPP

#include <Arduino.h>
#include "Oled.hpp"

enum class MenuPage
{
    MAIN,
    VOICE,
    BUTTON
};

enum class MenuMode
{
    NONE,
    VOICE_COMMAND,
    BUTTON_SELECT
};

enum class MenuEvent
{
    NONE,
    MODE_SELECTED,
    ACTION_SELECTED
};

class Menu
{
    public:

        Menu(Oled& oled, int selectPin, int confirmPin);

        void begin();
        MenuEvent update();

        MenuMode getMode();

        void showVoiceInstructions();
        void showButtonOptions();

    private:

        Oled& oled;

        const int SELECT_PIN;
        const int CONFIRM_PIN;

        MenuPage currentPage = MenuPage::MAIN;
        MenuMode selectedMode = MenuMode::NONE;

        int selection = 0;
        int voiceSelection = 0;
        int buttonSelection = 0;
        int scrollOffset = 0;

        const int BUTTON_OPTION_COUNT = 5;
        const int VISIBLE_OPTIONS = 3;

        bool lastSelectReading = HIGH;
        bool lastConfirmReading = HIGH;

        unsigned long lastSelectDebounce = 0;
        unsigned long lastConfirmDebounce = 0;
        const unsigned long DEBOUNCE_DELAY = 50;

        bool selectPressed();
        bool confirmPressed();

        void displayMainMenu();
        void displayVoiceMenu();
        void displayButtonMenu();
};

#endif