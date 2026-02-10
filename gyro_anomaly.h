#ifndef GYRO_ANOMALY_H
#define GYRO_ANOMALY_H
#include <Arduino.h>
#include "ICM_20948.h"

bool detectGyroAnomaly(ICM_20948_I2C *sensor);

#endif
