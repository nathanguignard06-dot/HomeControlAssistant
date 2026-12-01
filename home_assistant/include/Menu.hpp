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
    ACTION_SELECTED,
    VOICE_STARTED,
    VOICE_STOPPED
};

enum class MenuAction
{
    NONE,
    BRIGHTNESS_25,
    BRIGHTNESS_50,
    BRIGHTNESS_75,
    BRIGHTNESS_100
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
        void showRecordingStatus(bool recording);
        bool isVoiceListening();

        MenuAction selectedAction = MenuAction::NONE;
        MenuAction getSelectedAction();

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
        bool confirmButtonState = HIGH;
        bool voiceListening = false;

        unsigned long lastSelectDebounce = 0;
        unsigned long lastConfirmDebounce = 0;
        const unsigned long DEBOUNCE_DELAY = 50;

        bool selectPressed();
        int confirmEvent();

        void displayMainMenu();
        void displayVoiceMenu();
        void displayButtonMenu();
};

#endif