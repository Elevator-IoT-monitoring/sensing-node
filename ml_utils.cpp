#include "ml_utils.h"

bool detect_anomaly(float NMAX, float Z_THRESHOLD, float STD_DEV, float DEBOUNCE_COUNT, 
                    int* anomalyState, float* currMean, float currValue){

    if(!(*currMean)){
        *currMean = currValue;
    }

    float deviation = abs(currValue - (*currMean)) / STD_DEV;


    if (deviation > Z_THRESHOLD) {
        (*anomalyState)++;
    } else {
        if (*anomalyState > 0){
            (*anomalyState)--;
        } 
        
        float lambda = 1.0f / NMAX;
        (*currMean) = (1.0f - lambda) * (*currMean) + lambda * currValue;
    }

    return (*anomalyState >= DEBOUNCE_COUNT);

}

float get_deviation(float STD_DEV, float currMean, float currValue){
    return abs(currValue - (currMean)) / STD_DEV;
}