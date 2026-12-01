#include "include_all.h"

/*--- DEFINITIONS ---*/
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define SERIAL_BAUD_R8 115200

#define SELECT_BTN_PIN 27
#define CONFIRM_BTN_PIN 32

#define MIC_SCK 26
#define MIC_WS  25
#define MIC_SD  33

/*--- DECLARATIONS ---*/
Adafruit_SSD1306 screen(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Oled oled(screen);
Init_system initSystem(oled, SERIAL_BAUD_R8, SELECT_BTN_PIN, CONFIRM_BTN_PIN);

WiFiConnect wifi("ESP32_SETUP", oled);
WiFiClient networkClient;
MqttClient client(networkClient);
MqttCommunication mqtt(broker, port, client);

Microphone microphone(MIC_SCK, MIC_WS, MIC_SD, 16000, oled);
Menu menu(oled, SELECT_BTN_PIN, CONFIRM_BTN_PIN);

/*--- GLOBAL VARIABLES ---*/
bool applicationStarted = false;

bool microphoneReady    = false;
int16_t audioBuffer[Microphone::BUFFER_SIZE];
size_t samplesRead = 0;

bool lastSelectBtnRead  = HIGH;
bool selectBtnState     = HIGH;
bool lastConfirmBtnRead = HIGH;
bool confirmBtnState    = HIGH;

int page                = 0;
int state               = 0;
int brightnessValue     = -1;

// Application initializer
void startApplication()
{
    Serial.println("[SYSTEM] Starting application...");

    // Initialize microphone
    Wire.begin(21, 22);
    Wire.setClock(100000);

    microphoneReady = microphone.begin();
    if(!microphoneReady)
    {
        Serial.println("[MIC] Initialization failed!");
    }
    mqtt.begin();

    menu.begin();

    applicationStarted = true;

    Serial.println("[SYSTEM] Application started!");
}

void setup()
{
    initSystem.begin();

    oled.begin();
    delay(1000);

    if(wifi.begin())
    {
        Serial.println("[SYSTEM] WiFi ready");
        startApplication();
    }
}

void loop()
{
    if(!applicationStarted)
    {
        wifi.handleClient();

        //check if the user successfully configured WiFi
        if(wifi.isConnected())
        {
            oled.clearScreen();
            oled.screenSettings(1, 0, 6);
            Serial.println("[SYSTEM] WiFi configured!");
            oled.print("WiFi configured!");
            oled.screenSettings(1, 0, 16);
            oled.print("Starting application");
            oled.displayScreen();
            delay(1000);
            oled.clearScreen();

            startApplication();
        }
    }
    if(applicationStarted)
    {
        mqtt.poll();

        MenuEvent event = menu.update();
        if(event == MenuEvent::VOICE_STARTED)
        {
            Serial.println("[VOICE] Listening started!");
        }
        else if(event == MenuEvent::VOICE_STOPPED)
        {
            Serial.println("[VOICE] Listening stopped!");
        }
        else if(event == MenuEvent::ACTION_SELECTED)
        {
            MenuAction action = menu.getSelectedAction();
            switch(action)
            {
                case MenuAction::BRIGHTNESS_25:
                    Serial.println("Brightness: 25%");
                    brightnessValue = 25;
                    break;

                case MenuAction::BRIGHTNESS_50:
                    Serial.println("Brightness: 50%");
                    brightnessValue = 50;
                    break;

                case MenuAction::BRIGHTNESS_75:
                    Serial.println("Brightness: 75%");
                    brightnessValue = 75;
                    break;

                case MenuAction::BRIGHTNESS_100:
                    Serial.println("Brightness: 100%");
                    brightnessValue = 100;
                    break;

                default:
                    break;
            }

            if(brightnessValue != -1)
            {
                JsonDocument doc;

                doc["brightnessValue"] = brightnessValue;

                String json;
                serializeJson(doc, json);
                mqtt.publish(json, MqttTopics::buttonCmd);

                brightnessValue = -1;
            }
        }

        if(menu.isVoiceListening() && microphoneReady)
        {
            if(microphone.readPCM16(audioBuffer, Microphone::BUFFER_SIZE, samplesRead))
            {
                mqtt.publishBinary(reinterpret_cast<const uint8_t*>(audioBuffer), samplesRead * sizeof(int16_t), MqttTopics::voiceCmd);
            }
        }
    }
}
