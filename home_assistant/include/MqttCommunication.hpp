#ifndef MQTTCOMMUNICATION
#define MQTTCOMMUNICATION

#include "WiFiConnect.hpp"
#include <ArduinoMqttClient.h>
#include "MqttTopics.h"

class MqttCommunication
{
    public:

        /**
         * @brief MqttCommunication class constructor
         * 
         * @param char broker       : Broker address
         * @param int  port         : Port used by broker
         * @param MqttClient client : MqttClient object
         */
        MqttCommunication(const char broker[], int port, MqttClient& client);


        /**
         * @brief Initialise the MQTT connection.
         * 
         * @returns bool
         */
        bool begin();

        /**
         * @brief Keeping MQTT connection open
         */
        void poll();

        /**
         * @brief Function to publish messages to broker
         * 
         * @param String json   : Json message to send
         * @param char   topic  : Topic in which we send under
         */
        void publish(String json, const char topic[]);

        /**
         * @brief Publish binary data (audio)
         *
         * @param uint8_t* data     : Pointer to binary data
         * @param size_t dataSize   : Number of bytes to send
         * @param char topic        : MQTT topic
         */
        void publishBinary(const uint8_t* data, size_t dataSize, const char topic[]);

    private:

        const char* BROKER;
        const int PORT;

        MqttClient& mqttClient;
        static MqttCommunication* instance;

        //functions needed for callback
        static void onMqttMessageCallback(int messageSize);
        void onMqttMessage(int messageSize);
        void onMessage();

        /**
         * @brief Function allowing subscription of topics 
         */
        //void subscribeToTopics();
};
#endif