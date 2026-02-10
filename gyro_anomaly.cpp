#include "gyro_anomaly.h"


#define NMAX 100.0f
#define Z_THRESHOLD 5.0f // z-score value 

#define STD_DEV 1.28f 
#define SMOOTHING_ALPHA 0.25f  
#define DEBOUNCE_COUNT 5     

float currMean = 2.53f; 
float filteredMag = 2.53f;
int anomalyState = 0;


bool detectGyroAnomaly(ICM_20948_I2C *sensor){

    float gyroMagnitude = sqrt(sq(sensor->gyrX()) + sq(sensor->gyrY()) + sq(sensor->gyrZ()));

    filteredMag = (SMOOTHING_ALPHA * gyroMagnitude) + (1.0f - SMOOTHING_ALPHA) * filteredMag;

    float deviation = abs(filteredMag - currMean) / STD_DEV;

    Serial.print("gyro maggnitude: ");
    Serial.print(filteredMag);
    Serial.print(" currMean: ");
    Serial.println(currMean);

    if (deviation > Z_THRESHOLD) {
        anomalyState++;
    } else {
        if (anomalyState > 0){
            anomalyState--;
        } 
        
        float lambda = 1.0f / NMAX;
        currMean = (1.0f - lambda) * currMean + lambda * filteredMag;
    }

    return (anomalyState >= DEBOUNCE_COUNT);
}