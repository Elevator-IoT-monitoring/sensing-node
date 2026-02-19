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

    //float deviation = abs(filteredMag - gyroCurrMean) / STD_DEV;

    // Serial.print("gyro maggnitude: ");
    // Serial.print(filteredMag);
    // Serial.print("Gyro currMean: ");
    // Serial.println(gyroCurrMean);

    // if (deviation > Z_THRESHOLD) {
    //     gyroAnomalyState++;
    // } else {
    //     if (gyroAnomalyState > 0){
    //         gyroAnomalyState--;
    //     } 
        
    //     float lambda = 1.0f / NMAX;
    //     gyroCurrMean = (1.0f - lambda) * gyroCurrMean + lambda * filteredMag;
    // }

    // return (gyroAnomalyState >= DEBOUNCE_COUNT);

     return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &gyroAnomalyState, &gyroCurrMean, filteredMag);
}