#include "ml_utils.h"


#define NMAX 27.0f
#define Z_THRESHOLD 5.0f // z-score value 

#define STD_DEV 1.28f //1.078
#define SMOOTHING_ALPHA 0.8f  
#define DEBOUNCE_COUNT 3     

float gyroCurrMean = 0.0f; 
float filteredMag = 0.0f;
int gyroAnomalyState = 0;


bool detectGyroAnomaly(ICM_20948_I2C *sensor){

    float gyroMagnitude = sqrt(sq(sensor->gyrX()) + sq(sensor->gyrY()) + sq(sensor->gyrZ()));

    filteredMag = (SMOOTHING_ALPHA * gyroMagnitude) + (1.0f - SMOOTHING_ALPHA) * filteredMag;

     return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &gyroAnomalyState, &gyroCurrMean, filteredMag);
}

float getGyroDeviation(){
    return get_deviation(STD_DEV, gyroCurrMean, filteredMag);
}