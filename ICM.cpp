#include "ICM.hpp"

static ICM_20948_I2C gyroInertialSensor;

void ICM::setup()
{

	gyroInertialSensor.begin(Wire, 1);
}

ICM_20948_I2C* ICM::read(bool *error)
{
    gyroInertialSensor.getAGMT();
	*error = (gyroInertialSensor.dataReady());
	return &gyroInertialSensor;
}

ICM_20948_I2C* ICM::read()
{
	bool error;
	return read(&error);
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
