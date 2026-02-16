#include "ml_utils.h"


#define NMAX 27.0f
#define Z_THRESHOLD 5.0f // z-score value 

#define STD_DEV 17.86f //1.078
#define SMOOTHING_ALPHA 0.25f  
#define DEBOUNCE_COUNT 5     

float zAccCurrMean = 0.0f;
int zAccAnomalyState = 0;


bool detectZAccelerationAnomaly(ICM_20948_I2C *sensor){

    float zAcc = sensor->accZ();

    // filteredMag = (SMOOTHING_ALPHA * gyroMagnitude) + (1.0f - SMOOTHING_ALPHA) * filteredMag;

    Serial.print("gyro maggnitude: ");
    Serial.print(zAcc);
    Serial.print("Gyro currMean: ");
    Serial.println(zAccCurrMean);


     return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &zAccAnomalyState, &zAccCurrMean, zAcc);
}