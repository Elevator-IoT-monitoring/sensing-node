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

// start flag, used to begin sensors by pressing button A
bool startFlag = false;
float referencePressure = 0.0f;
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

        referencePressure = jsonData["pressure"].as<float>();
    };
    CustomBLEClient::config.writeCallback = [&]()
    {
        JsonDocument doc;

        ICM_20948_I2C *IMUSensorData = ICM::read();
        BMP5::Data BMPSensorData = BMP5::read();

        doc["sensors"]["pressure"]["timestamp"] = millis();
        doc["sensors"]["pressure"]["value"] = BMPSensorData.pressure;

        doc["sensors"]["temperature"]["timestamp"] = millis();
        doc["sensors"]["temperature"]["value"] = BMPSensorData.temperature;

        float acceleration_magnitude = sqrt(sq(IMUSensorData->accX()) + sq(IMUSensorData->accY()) + sq(IMUSensorData->accZ()));

        doc["sensors"]["acceleration"]["timestamp"] = millis();
        doc["sensors"]["acceleration"]["value"] = acceleration_magnitude;

        float gyroscope_magnitude = sqrt(sq(IMUSensorData->gyrX()) + sq(IMUSensorData->gyrY()) + sq(IMUSensorData->gyrZ()));

        doc["sensors"]["gyroscope"]["timestamp"] = millis();
        doc["sensors"]["gyroscope"]["value"] = gyroscope_magnitude;

        float magnetic_magnitude = sqrt(sq(IMUSensorData->magX()) + sq(IMUSensorData->magY()) + sq(IMUSensorData->magZ()));

        doc["sensors"]["magnetic"]["timestamp"] = millis();
        doc["sensors"]["magnetic"]["value"] = magnetic_magnitude;

        doc["sendToFirebase"] = true;

        if(detectTempAnomaly(BMPSensorData.temperature)){
            String anomalyName = ("A" + std::to_string(anomaly_counter++)).c_str();
            doc["anomalies"][anomalyName]["timestamp"] = millis();
            doc["anomalies"][anomalyName]["type"] = "temperature";
            doc["anomalies"][anomalyName]["value"] = BMPSensorData.temperature;
            doc["anomalies"][anomalyName]["score"] = anomaly_counter;
        }

        if(detectGyroAnomaly(IMUSensorData)){
            String anomalyName = ("A" + std::to_string(anomaly_counter++)).c_str();
            doc["anomalies"][anomalyName]["timestamp"] = millis();
            doc["anomalies"][anomalyName]["type"] = "gyroscope";
            doc["anomalies"][anomalyName]["value"] = gyroscope_magnitude;
            doc["anomalies"][anomalyName]["score"] = anomaly_counter;
        }

        doc["status"]["elevator"]["floor"] = detect_floor(BMPSensorData.pressure - referencePressure);

        String json;
        serializeJson(doc, json);
        return json;
    };

    CustomBLEClient::setup();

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

/*
-----------------------------
Data for recording is in the format:

time_passed , temperature_value , presure_value , door_open , acceleratio_x , acceleratio_y , acceleratio_z , gyroscope_x , gyroscope_y , gyroscope_z , magnetic_x , magnetic_y , magnetic_z

-----------------------------
*/

void loop()
{

    CustomBLEClient::loop();

    if (!startFlag && digitalRead(SWA_IO) == HIGH)
    {
        startFlag = true;
        diodes(1);
    }
    else if (startFlag)
    {
        ICM_20948_I2C *IMUSensorData = ICM::read();
        Serial.println(detect_floor(BMP5::read().pressure));
        if (detectTempAnomaly(BMP5::read().temperature))
        {
            Serial.println();
            Serial.println();
            Serial.println("TEMPERATURE ANOMALY!!!");
            Serial.println();
        }
        if (detectGyroAnomaly(IMUSensorData))
        {
            Serial.println();
            Serial.println();
            Serial.println("GYRO ANOMALY!!!");
            Serial.println();
        }

        if (detectZAccelerationAnomaly(IMUSensorData))
        {
            Serial.println();
            Serial.println();
            Serial.println("Z ACC ANOMALY!!!");
            Serial.println();
        }
        if (detectXYAccelerationAnomaly(IMUSensorData))
        {
            Serial.println();
            Serial.println();
            Serial.println("XY ACC ANOMALY!!!");
            Serial.println();
        }
    }
    else
    {
        Serial.println("Not started");
    }
    // loop 5 times a second
    delay(200);
}
