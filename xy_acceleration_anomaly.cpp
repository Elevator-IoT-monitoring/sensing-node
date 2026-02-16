#include "ml_utils.h"


#define NMAX 27.0f
#define Z_THRESHOLD 5.0f // z-score value 

#define STD_DEV 1.28f //1.078
#define SMOOTHING_ALPHA 0.25f  
#define DEBOUNCE_COUNT 5     

float xyAccCurrMean = 0.0f;
int xyAccAnomalyState = 0;


bool detectXYAccelerationAnomaly(ICM_20948_I2C *sensor){

    float xyAccMagnitude = sqrt(sq(sensor->accX()) + sq(sensor->accY()));

    // filteredMag = (SMOOTHING_ALPHA * gyroMagnitude) + (1.0f - SMOOTHING_ALPHA) * filteredMag;

    Serial.print("gyro maggnitude: ");
    Serial.print(xyAccMagnitude);
    Serial.print("Gyro currMean: ");
    Serial.println(xyAccCurrMean);


     return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &xyAccAnomalyState, &xyAccCurrMean, xyAccMagnitude);
}