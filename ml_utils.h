#ifndef ML_UTILS_H
#define ML_UTILS_H
#include <Arduino.h>
#include "ICM_20948.h"

bool detect_anomaly(float NMAX, float Z_THRESHHOLD, float STD_DEV, float DEBOUNCE_COUNT,
                    int* anomalyState, float* currMean, float currValue);

bool detectGyroAnomaly(ICM_20948_I2C *sensor);

int detect_floor(float pressure);

bool detectTempAnomaly(float temperature);

bool detectXYAccelerationAnomaly(ICM_20948_I2C *sensor);

bool detectZAccelerationAnomaly(ICM_20948_I2C *sensor);

#endif
