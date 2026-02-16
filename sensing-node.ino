#include <Wire.h>
#include "SparkFun_BMP581_Arduino_Library.h"
#include "ICM_20948.h"
#include "dsplp_io.h"

#include "led_control.h"

#include "BLE.hpp"

// model script includes
#include "ml_utils.h"

//

// This is used as the I2C address parameter for the ICM gyro-inertial sensor
#define AD0_VAL 1

// This is used as the I2C address parameter for the BMP pressure sensor
uint8_t i2cAddress = BMP581_I2C_ADDRESS_DEFAULT; // 0x47

// Here we create a sensor object for both the BMP and the ICM
BMP581 pressureSensor;
ICM_20948_I2C gyroInertialSensor;

// start flag, used to begin sensors by pressing button A
bool startFlag = false;

String lastAnomaly = "no anomaly yet";

void setup()
{
    BLE::setup();

    BLE::config.readCallback = [&](String message)
    {
        Serial.printf("Read from server: '%s'\n", message.c_str());
    };

    BLE::config.writeCallback = [&]()
	{
		return lastAnomaly;
	};

    pinMode(SWA_IO, INPUT); // use button A as start sensors button

    // Start serial
    Serial.begin(115200);

  

    // Initialise the I2C bus on the data and clock pins of the ESP
    //(Same as the ones used for the built in temp sensor)
    Wire.begin(TMP_SDA_IO, TMP_SCL_IO);
    Wire.setClock(400000);

    // keeps track of the initialization state of the gyro-unertial sensor
    bool gyroInertialSensorInitialized = false;

    // Begin the gyro-inertial sensors I2C communication
    gyroInertialSensor.begin(Wire, AD0_VAL);

    Serial.print(F("Initialization of the ICM sensor returned: "));
    Serial.println(gyroInertialSensor.statusString());

    // Check if either of the sensors is connected and initialize
    // the beginI2C function for the pressure sensor here itself performs an init attempt
    while ((pressureSensor.beginI2C(i2cAddress) != BMP5_OK) && (!gyroInertialSensorInitialized))
    {
        // If not retry (for the gyro-inertial)
        if (!gyroInertialSensorInitialized)
        {
            gyroInertialSensor.begin(Wire, AD0_VAL);

            Serial.print(F("Initialization of the ICM sensor returned: "));
            Serial.println(gyroInertialSensor.statusString());
            if (gyroInertialSensor.status != ICM_20948_Stat_Ok)
            {
                Serial.println("Trying again...");
            }
            else
            {
                gyroInertialSensorInitialized = true;
            }
        }
        else
        {
            // Not connected, inform user
            Serial.println("Error: BMP581 not connected, check wiring and I2C address!");
        }
        // Wait a bit to see if connection is established
        delay(1000);
    }

    Serial.println("BMP581 connected!");
    Serial.println("ICM20948 connected!");

    diodes(0b00000000);
}

/*
-----------------------------
Data for recording is in the format:

time_passed , temperature_value , presure_value , door_open , acceleratio_x , acceleratio_y , acceleratio_z , gyroscope_x , gyroscope_y , gyroscope_z , magnetic_x , magnetic_y , magnetic_z

-----------------------------
*/

void loop()
{

    BLE::loop();

    if (!startFlag && digitalRead(SWA_IO) == HIGH)
    {
        startFlag = true;
        diodes(1);
    }
    else if(startFlag)
    {
        // Get measurements from the pressure sensor
        bmp5_sensor_data pressureSensorData = {0, 0};
        int8_t err = pressureSensor.getSensorData(&pressureSensorData);

        // Check whether data was acquired successfully
        if (err == BMP5_OK)
        {
            // Acquisistion succeeded, print pressure

            // Serial.print("Pressure (Pa): ");
            // Serial.println(pressureSensorData.pressure);
            Serial.println(detect_floor(pressureSensorData.pressure));
            if (detectTempAnomaly(pressureSensorData.temperature))
            {
                Serial.println();
                Serial.println();
                Serial.println("TEMPERATURE ANOMALY!!!");
                lastAnomaly = "TEMPERATURE ANOMALY!!!";
                Serial.println();
            }
        }
        else
        {
            // Acquisition failed, most likely a communication error (code -2)
            Serial.print("Error getting data from sensor! Error code: ");
            Serial.println(err);
        }

        // Check on the gyro-inertial sensor data
        if (gyroInertialSensor.dataReady())
        {
            gyroInertialSensor.getAGMT(); // The values are only updated when you call 'getAGMT'

            // Serial.println("ICM Sensor: ");
            // printScaledAG(&gyroInertialSensor); // This function takes into account the scale settings from when the measurement was made to calculate the values with units

            if (detectGyroAnomaly(&gyroInertialSensor))
            {
                Serial.println();
                Serial.println();
                Serial.println("GYRO ANOMALY!!!");
                lastAnomaly = "GYRO ANOMALY!!!";
                Serial.println();
            }

            if (detectZAccelerationAnomaly(&gyroInertialSensor))
            {
                Serial.println();
                Serial.println();
                Serial.println("Z ACC ANOMALY!!!");
                lastAnomaly = "Z ACC ANOMALY!!!";
                Serial.println();
            }

            delay(30);
        }
        else
        {
            Serial.println("Waiting for data");
            delay(500);
        }

        // Only perform every second
    }else{
        Serial.println("Not started");
    }
    delay(200);
}

/**
 * Helper functrion for nicer Serial printing
 */
void printFormattedFloat(float val, uint8_t leading, uint8_t decimals)
{
    float aval = abs(val);
    if (val < 0)
    {
        Serial.print("-");
    }
    else
    {
        Serial.print(" ");
    }
    for (uint8_t indi = 0; indi < leading; indi++)
    {
        uint32_t tenpow = 0;
        if (indi < (leading - 1))
        {
            tenpow = 1;
        }
        for (uint8_t c = 0; c < (leading - 1 - indi); c++)
        {
            tenpow *= 10;
        }
        if (aval < tenpow)
        {
            Serial.print("0");
        }
        else
        {
            break;
        }
    }
    if (val < 0)
    {
        Serial.print(-val, decimals);
    }
    else
    {
        Serial.print(val, decimals);
    }
}

/**
 *Function to print desired gyro-inertial sensor values to Serial
 */
void printScaledAG(ICM_20948_I2C *sensor)
{
    Serial.print("Scaled. Acc (mg) [ ");
    printFormattedFloat(sensor->accX(), 5, 2);
    Serial.print(", ");
    printFormattedFloat(sensor->accY(), 5, 2);
    Serial.print(", ");
    printFormattedFloat(sensor->accZ(), 5, 2);
    Serial.print(" ], Gyr (DPS) [ ");
    printFormattedFloat(sensor->gyrX(), 5, 2);
    Serial.print(", ");
    printFormattedFloat(sensor->gyrY(), 5, 2);
    Serial.print(", ");
    printFormattedFloat(sensor->gyrZ(), 5, 2);
    Serial.println();
}
