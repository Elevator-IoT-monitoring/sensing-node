#include "ml_utils.h"


#define NMAX 27.0f
#define Z_THRESHOLD 5.0f // z-score Value 

#define STD_DEV 17.86f
#define SMOOTHING_ALPHA 0.25f  
#define DEBOUNCE_COUNT 5     

float zAccCurrMean = 0.0f;
int zAccAnomalyState = 0;
float zValue;

bool detectZAccelerationAnomaly(ICM_20948_I2C *sensor){

    float zAcc = sensor->accZ();
    zValue = zAcc;

    // filteredMag = (SMOOTHING_ALPHA * gyroMagnitude) + (1.0f - SMOOTHING_ALPHA) * filteredMag;

    // Serial.print("Z acceleration maggnitude: ");
    // Serial.print(zAcc);
    // Serial.print(" Z acceleration currMean: ");
    // Serial.println(zAccCurrMean);


     return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &zAccAnomalyState, &zAccCurrMean, zAcc);
}

float getZDeviation(){
    return get_deviation(STD_DEV, zAccCurrMean, zValue);
}