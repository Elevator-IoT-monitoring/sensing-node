#include <Wire.h>
#include "SparkFun_BMP581_Arduino_Library.h"
#include "ICM_20948.h"
#include "dsplp_io.h"

#include "led_control.h"

#include "CustomBLEClient.hpp"
#include "BMP5.hpp"
#include "ICM.hpp"

// model script includes
#include "ml_utils.h"

#include <ArduinoJson.h>

float referencePressure = 0.0f;

unsigned long long referenceTime = 0;
unsigned long long millisSinceLastCom = 0;

int queueIdCounter = 0;
int queueIdToBeAcknowledged = 0;

String readingBuffer = "Reading buffer empty";
static bool waitingForAck = false;

int sensorReadingCooldown = 0;

int anomaly_counter = 0;

void setup()
{

    CustomBLEClient::config.gatewayService = BLEUUID("feedfeed-feed-feed-feed-feedfeedfeed");
    CustomBLEClient::config.gatewayCharacteristic = BLEUUID("beefbeef-beef-beef-beef-beefbeefbeef");
    CustomBLEClient::config.readCallback = [&](String message)
    {
        Serial.printf("[%lu] Message from server: '%s'\n", millis(), message.c_str());

        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, message);
        if (error)
        {
            Serial.printf("Somthing wrogn\n");
            return;
        }

        JsonObject jsonData = doc.as<JsonObject>();

        referencePressure = jsonData["bmp"]["pressure"].as<float>();
        referenceTime = jsonData["time"]["secondsSinceEpoch"].as<long>() * 1000;
        millisSinceLastCom = millis();

        int previousWrittenQueueId = jsonData["lastQueueIdAcked"].as<int>();

        if (previousWrittenQueueId == queueIdToBeAcknowledged)
        {
            waitingForAck = false;
        }

        Serial.println(previousWrittenQueueId);
        Serial.println(queueIdToBeAcknowledged);
        Serial.println(queueIdCounter);
    };
    // writeCallback will be used to pop messages from the internal queue.
    CustomBLEClient::config.writeCallback = [&]()
    {

        if (CustomBLEClient::hasPendingMessages())
        {
            if (!waitingForAck)
            {
                waitingForAck = true;

                //sync current internal queueid to set queueid
                JsonDocument doc;
                readingBuffer = CustomBLEClient::getNextMessage();
                deserializeJson(doc, readingBuffer);
                queueIdToBeAcknowledged = doc["queueId"];

                return readingBuffer;
            }
            else
            {
                return readingBuffer;
            }
        }
        return String("");
    };

    //CustomBLEClient::setup();

    pinMode(SWA_IO, INPUT); // use button A as start sensors button

    // Start serial
    Serial.begin(115200);

    // Initialise the I2C bus on the data and clock pins of the ESP
    //(Same as the ones used for the built in temp sensor)
    Wire.begin(TMP_SDA_IO, TMP_SCL_IO);
    Wire.setClock(400000);

    BMP5::setup();
    ICM::setup();
}


unsigned long getTimestamp()
{
    return (referenceTime - millisSinceLastCom + millis()) / 1000;
};

void loop()
{

    //CustomBLEClient::loop();

    static unsigned long someTimestamp = millis();
    if (millis() - someTimestamp < 200) return;
    someTimestamp = millis();

    ICM_20948_I2C *IMUSensorData = ICM::read();
    BMP5::Data BMPSensorData = BMP5::read();

    sensorReadingCooldown++;

    float acceleration_magnitude = sqrt(sq(IMUSensorData->accX()) + sq(IMUSensorData->accY()) + sq(IMUSensorData->accZ()));
    float gyroscope_magnitude = sqrt(sq(IMUSensorData->gyrX()) + sq(IMUSensorData->gyrY()) + sq(IMUSensorData->gyrZ()));
    float magnetic_magnitude = sqrt(sq(IMUSensorData->magX()) + sq(IMUSensorData->magY()) + sq(IMUSensorData->magZ()));

    int doorState = detectDoor(IMUSensorData);

    bool shouldSend = false;

    // Build JSON payload and enqueue for sending over BLE
    {
        JsonDocument doc;
        if(sensorReadingCooldown >= 10){
            sensorReadingCooldown = 0;
            Serial.print("Recording Sensor now ->");
            
            doc["sensors"]["pressure"]["value"] = BMPSensorData.pressure;
            
            doc["sensors"]["temperature"]["value"] = BMPSensorData.temperature;
            
            doc["sensors"]["acceleration"]["value"] = acceleration_magnitude;
            
            doc["sensors"]["gyroscope"]["value"] = gyroscope_magnitude;
            
            doc["sensors"]["magnetic"]["value"] = magnetic_magnitude;

            shouldSend = true;

            doc["status"]["elevator"]["floor"] = detect_floor(BMPSensorData.pressure - referencePressure);
            if (!doorState)
            {
                doc["status"]["elevator"]["door"] = "static";
            }
        }
        
        // if (detectTempAnomaly(BMPSensorData.temperature))
        // {
        //     shouldSend = true;
        //     Serial.println();
        //     Serial.println();
        //     Serial.println("TEMP ANOMALY!!!");
        //     Serial.println();
        //     String anomalyName = ("A" + std::to_string(anomaly_counter++)).c_str();
        //     doc["anomalies"][anomalyName]["type"] = "temperature";
        //     doc["anomalies"][anomalyName]["value"] = BMPSensorData.temperature;
        //     doc["anomalies"][anomalyName]["ML"]["deviation"] = getTempDeviation();
        // }

        // if (detectGyroAnomaly(IMUSensorData))
        // {
        //     shouldSend = true;
        //     Serial.println();
        //     Serial.println();
        //     Serial.println("GYRO ANOMALY!!!");
        //     Serial.println();
        //     String anomalyName = ("A" + std::to_string(anomaly_counter++)).c_str();
        //     doc["anomalies"][anomalyName]["type"] = "gyroscope";
        //     doc["anomalies"][anomalyName]["value"] = gyroscope_magnitude;
        //     doc["anomalies"][anomalyName]["ML"]["deviation"] = getGyroDeviation();
        // }
        
        // if (detectZAccelerationAnomaly(IMUSensorData))
        // {
        //     shouldSend = true;
        //     Serial.println();
        //     Serial.println();
        //     Serial.println("Z acceleration ANOMALY!!!");
        //     Serial.println();
        //     String anomalyName = ("A" + std::to_string(anomaly_counter++)).c_str();
        //     doc["anomalies"][anomalyName]["type"] = "z-acceleration";
        //     doc["anomalies"][anomalyName]["value"] = IMUSensorData->accZ();
        //     doc["anomalies"][anomalyName]["ML"]["deviation"] = getZDeviation();
        // }
        
        // if (detectXYAccelerationAnomaly(IMUSensorData))
        // {
        //     shouldSend = true;
        //     Serial.println();
        //     Serial.println();
        //     Serial.println("XY acceleration ANOMALY!!!");
        //     Serial.println();
        //     String anomalyName = ("A" + std::to_string(anomaly_counter++)).c_str();
        //     doc["anomalies"][anomalyName]["type"] = "xy-acceleration";
        //     doc["anomalies"][anomalyName]["value"] = sq(IMUSensorData->accX());
        //     doc["anomalies"][anomalyName]["ML"]["deviation"] = getXYDeviation();
        // }

        if (doorState)
        {
            shouldSend = true;
            Serial.println();
            Serial.println();
            Serial.print("Door state: ");
            Serial.println(doorState);
            Serial.println();
            if(doorState == 1){
                doc["status"]["elevator"]["door"] = "opening";
            }else if(doorState == 2){
                doc["status"]["elevator"]["door"] = "closing";
            }
        }

        if(shouldSend){
            doc["timestamp"] = getTimestamp();
            doc["queueId"] = queueIdCounter++;
            doc["sendToFirebase"] = true;
        }


        if(!doc.isNull()){
            String json;
            serializeJson(doc, json);
            Serial.println("-----------------------------Reading push");
            CustomBLEClient::enqueueMessage(json);
        }
    }
}

