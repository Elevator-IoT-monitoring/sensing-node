#include "ml_utils.h"

const int GAP = 15;
float historyX[GAP], historyY[GAP], historyZ[GAP];
int insertIdx = 0;
bool bufferFull = false;

#define DOOR_DETECT_DEBOUNCE_COUNT 7 //5 works kinda
int debounceCounter = 0;
int lastState = 0;

const float mu[4] = {0.054194, -0.070419, -0.078256, 12.453395}; 
const float sigma[4] = {8.651343, 4.357540, 10.889634, 7.565104};
//parameters for 15 gap
const float theta[3][5] = {{2.6094,  -0.8062,   0.6527,   0.6686,   0.7813},
                            {0.4507,  -1.2938,   1.3154,   0.9626,    1.1420},
                            {-3.0601,  2.1000,   -1.9681,  -1.6312,  -1.9233}};
//parameters for 10 gap
// const float theta[3][5] = {{3.4151, -0.5164, 0.4093, 0.4495, 1.8753},
//                            {-0.5819, -2.0488, 1.4270, 2.5951, 0.0149},
//                            {-2.8332, 2.5652, -1.8363, -3.0446, -1.8901}};

int detectDoor(ICM_20948_I2C *sensor) {

    float bx = sensor->magX();
    float by = sensor->magY();
    float bz = sensor->magZ();

    historyX[insertIdx] = bx;
    historyY[insertIdx] = by;
    historyZ[insertIdx] = bz;

    int oldIdx = (insertIdx + 1) % GAP;
    
    if (!bufferFull) {
        insertIdx = (insertIdx + 1) % GAP;
        if (insertIdx == 0) bufferFull = true;
        Serial.println("wait for buff");
        return 0; // Waiting for buffer to fill
    }

    //get deltas
    float dLx = bx - historyX[oldIdx];
    float dLy = by - historyY[oldIdx];
    float dLz = bz - historyZ[oldIdx];
    float dLMag = sqrt(dLx*dLx + dLy*dLy + dLz*dLz);

    insertIdx = (insertIdx + 1) % GAP;

    //scale Features
    float x[5];
    x[0] = 1.0; // Bias
    x[1] = (dLx - mu[0]) / sigma[0];
    x[2] = (dLy - mu[1]) / sigma[1];
    x[3] = (dLz - mu[2]) / sigma[2];
    x[4] = (dLMag - mu[3]) / sigma[3];

    //score and classify
    float scores[3] = {0, 0, 0};
    for (int k = 0; k < 3; k++) {
        for (int j = 0; j < 5; j++) {
            scores[k] += x[j] * theta[k][j];
        }
    }

    //0: Static, 1: Opening, 2: Closing
    int state;
    if (scores[0] > scores[1] && scores[0] > scores[2]){
        state = 0;
        //return 0;
    }else if (scores[1] > scores[2]){
        state = 1;
        //return 1;
    }else{
        state = 2;
    }
    //return 2;

    int finalResult = 0;
    //debouncing mechanism for more stable readings
    if(state == 1){
        if(lastState==state){
            debounceCounter++;
        }else{
            debounceCounter = 0;
        }
        if(debounceCounter>=DOOR_DETECT_DEBOUNCE_COUNT){
            finalResult = 1;
        }
    }else if (state == 2){
        if(lastState==state){
            debounceCounter++;
        }else{
            debounceCounter = 0;
        }
        if(debounceCounter>=DOOR_DETECT_DEBOUNCE_COUNT){
            finalResult = 2;
        }
    }
    lastState = state;

    return lastState;
}