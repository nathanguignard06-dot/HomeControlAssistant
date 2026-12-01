#include "include_all.h"

/*--- DEFINITIONS ---*/
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BUTTON_PIN 27

// Microphone configs
#define MIC_SCK 26
#define MIC_WS  25
#define MIC_SD  33

/*--- DECLARATIONS ---*/
Adafruit_SSD1306 screen(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Oled oled(screen);

WiFiConnect wifi("ESP32_SETUP", oled);

Microphone microphone(MIC_SCK, MIC_WS, MIC_SD, 16000);

/*--- GLOBAL VARIABLES ---*/
bool applicationStarted = false;
bool microphoneReady = false;

bool lastButtonReading = HIGH;
bool buttonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long DEBOUNCE_DELAY = 30;

// Application initializer
void startApplication()
{
    Serial.println("[SYSTEM] Starting application...");

    // Initialize microphone
    microphoneReady = microphone.begin();

    if(!microphoneReady)
    {
        Serial.println("[MIC] Initialization failed!");
    }

    applicationStarted = true;

    Serial.println("[SYSTEM] Application started!");
}

void setup()
{
    Serial.begin(115200);
    while(!Serial) {}

    Wire.begin(21, 22);
    Wire.setClock(100000);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("\nSerial communication started");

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

            startApplication();
        }
    }
    if(applicationStarted)
    {
        //main code in here
    }
}
