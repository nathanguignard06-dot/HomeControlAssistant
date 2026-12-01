#include "Menu.hpp"

Menu::Menu(Oled& oled, int selectPin, int confirmPin): oled(oled), SELECT_PIN(selectPin), CONFIRM_PIN(confirmPin) {}

bool Menu::selectPressed()
{
    bool currentReading = digitalRead(SELECT_PIN);
    if(currentReading != lastSelectReading)
    {
        lastSelectDebounce = millis();
    }

    lastSelectReading = currentReading;
    if((millis() - lastSelectDebounce) > DEBOUNCE_DELAY)
    {
        static bool buttonState = HIGH;
        if(currentReading != buttonState)
        {
            buttonState = currentReading;
            if(buttonState == LOW)
            {
                return true;
            }
        }
    }
    return false;
}

bool Menu::confirmPressed()
{
    bool currentReading = digitalRead(CONFIRM_PIN);
    if(currentReading != lastConfirmReading)
    {
        lastConfirmDebounce = millis();
    }

    lastConfirmReading = currentReading;
    if((millis() - lastConfirmDebounce) > DEBOUNCE_DELAY)
    {
        static bool buttonState = HIGH;
        if(currentReading != buttonState)
        {
            buttonState = currentReading;
            if(buttonState == LOW)
            {
                return true;
            }
        }
    }
    return false;
}

void Menu::begin()
{
    currentPage = MenuPage::MAIN;
    selectedMode = MenuMode::NONE;
    selection = 0;

    displayMainMenu();
}

MenuEvent Menu::update()
{
    switch(currentPage)
    {
        case MenuPage::MAIN:
            if(selectPressed())
            {
                selection = (selection + 1) % 2;
                displayMainMenu();
            }

            if(confirmPressed())
            {
                if(selection == 0)
                {
                    selectedMode = MenuMode::VOICE_COMMAND;
                    currentPage = MenuPage::VOICE;
                    displayVoiceMenu();
                }
                else
                {
                    selectedMode = MenuMode::BUTTON_SELECT;
                    currentPage = MenuPage::BUTTON;
                    displayButtonMenu();
                }
                return MenuEvent::MODE_SELECTED;
            }
            break;

        case MenuPage::VOICE:
            if(selectPressed())
            {
                voiceSelection = (voiceSelection + 1) % 2;
                displayVoiceMenu();
            }

            if(confirmPressed())
            {
                if(voiceSelection == 0)
                {
                    // Start voice command
                    return MenuEvent::ACTION_SELECTED;
                }
                else
                {
                    // Return to main menu
                    currentPage = MenuPage::MAIN;
                    selectedMode = MenuMode::NONE;
                    selection = 0;
                    displayMainMenu();
                }
            }
            break;

        case MenuPage::BUTTON:
            if(selectPressed())
            {
                buttonSelection++;
                if(buttonSelection >= BUTTON_OPTION_COUNT)
                {
                    buttonSelection = 0;
                }

                // Scroll down if necessary
                if(buttonSelection >= scrollOffset + VISIBLE_OPTIONS)
                {
                    scrollOffset++;
                }
                // Reset scroll when returning to first option
                if(buttonSelection == 0)
                {
                    scrollOffset = 0;
                }
                displayButtonMenu();
            }

            if(confirmPressed())
            {
                if(buttonSelection == BUTTON_OPTION_COUNT - 1)
                {
                    currentPage = MenuPage::MAIN;
                    selectedMode = MenuMode::NONE;
                    selection = 0;
                    buttonSelection = 0;
                    scrollOffset = 0;
                    displayMainMenu();
                }
                else
                {
                    return MenuEvent::ACTION_SELECTED;
                }
            }
            break;
    }
    return MenuEvent::NONE;
}

void Menu::displayMainMenu()
{
    oled.clearScreen();
    oled.screenSettings(1, 16, 6);
    oled.print("MENU");
    oled.screenSettings(1, 0, 16);
    oled.print(selection == 0 ? "> Voice command" : "  Voice command");
    oled.screenSettings(1, 0, 30);
    oled.print(selection == 1 ? "> Button select" : "  Button select");
    oled.displayScreen();
}

void Menu::displayVoiceMenu()
{
    oled.clearScreen();
    oled.screenSettings(1, 0, 6);
    oled.print("VOICE COMMAND");
    oled.screenSettings(1, 0, 25);
    oled.print(voiceSelection == 0 ? "> Start command" : "  Start command");
    oled.screenSettings(1, 0, 40);
    oled.print(voiceSelection == 1 ? "> Return" : "  Return");
    oled.displayScreen();
}

void Menu::displayButtonMenu()
{
    const char* options[] =
    {
        "Brightness 25%",
        "Brightness 50%",
        "Brightness 75%",
        "Brightness 100%",
        "Return"
    };

    oled.clearScreen();
    oled.screenSettings(1, 0, 6);
    oled.print("BUTTON SELECT");
    for(int i = 0; i < VISIBLE_OPTIONS; i++)
    {
        int optionIndex = i + scrollOffset;
        if(optionIndex >= BUTTON_OPTION_COUNT)
        {
            break;
        }
        
        oled.screenSettings(1, 0, 18 + (i * 14));;
        if(buttonSelection == optionIndex)
        { 
            oled.print("> ");
        }
        else
        {
            oled.print("  ");
        }            
        oled.print(options[optionIndex]);
    }
    oled.displayScreen();
}