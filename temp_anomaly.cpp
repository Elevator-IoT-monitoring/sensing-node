#include "ml_utils.h"


#define NMAX 27.0f
#define Z_THRESHOLD 5.0f // z-score Value 

#define STD_DEV 0.3f //0.08f
#define SMOOTHING_ALPHA 0.25f  
#define DEBOUNCE_COUNT 3     

float tempCurrMean = 0.0f; 
int tempAnomalyState = 0;
float tempValue = 0;

bool detectTempAnomaly(float temperature){

    tempValue = temperature;
    // Serial.print("temperature: ");
    // Serial.print(temperature);
    // Serial.print("Temperature currMean: ");
    // Serial.println(tempCurrMean);

    return detect_anomaly(NMAX, Z_THRESHOLD, STD_DEV, DEBOUNCE_COUNT,
                          &tempAnomalyState, &tempCurrMean, temperature);
}

float getTempDeviation(){
    return get_deviation(STD_DEV, tempCurrMean, tempValue);
}