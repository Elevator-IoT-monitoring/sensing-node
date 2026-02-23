#include "ml_utils.h"


#define NMAX 27.0f
#define Z_THRESHOLD 5.0f // z-score Value 

#define STD_DEV 10.65f
#define SMOOTHING_ALPHA 0.25f  
#define DEBOUNCE_COUNT 5     

float xyAccCurrMean = 0.0f;
int xyAccAnomalyState = 0;
float xyValue = 0;

bool detectXYAccelerationAnomaly(ICM_20948_I2C *sensor){

    float xyAccMagnitude = sqrt(sq(sensor->accX()) + sq(sensor->accY()));

    xyValue = xyAccMagnitude;

    // filteredMag = (SMOOTHING_ALPHA * gyroMagnitude) + (1.0f - SMOOTHING_ALPHA) * filteredMag;

    // Serial.print("xy acceleration maggnitude: ");
    // Serial.print(xyAccMagnitude);
    // Serial.print(" xy acceleration currMean: ");
    // Serial.println(xyAccCurrMean);


     return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &xyAccAnomalyState, &xyAccCurrMean, xyAccMagnitude);
}

float getXYDeviation(){
    return get_deviation(STD_DEV, xyAccCurrMean, xyValue);
}