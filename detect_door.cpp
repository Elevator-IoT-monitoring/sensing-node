#include "ml_utils.h"

const int GAP = 20;
float historyX[GAP], historyY[GAP], historyZ[GAP];
int insertIdx = 0;
bool bufferFull = false;

// Use the Mu, Sigma, and Theta from the MATLAB output above
const float mu[4] = {0.054194, -0.070419, -0.078256, 12.453395}; 
const float sigma[4] = {8.651343, 4.357540, 10.889634, 7.565104};
const float theta[3][5] = {{2.6094,  -0.8062,   0.6527,   0.6686,   0.7813},
                            {0.4507,  -1.2938,   1.3154,   0.9626,    1.1420},
                            {-3.0601,  2.1000,   -1.9681,  -1.6312,  -1.9233}}; // 5 columns because of Bias + 4 features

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
        return 0; // Waiting for buffer to fill
    }

    // 3. Calculate Long Delta
    float dLx = bx - historyX[oldIdx];
    float dLy = by - historyY[oldIdx];
    float dLz = bz - historyZ[oldIdx];
    float dLMag = sqrt(dLx*dLx + dLy*dLy + dLz*dLz);

    // 4. Update index for next time
    insertIdx = (insertIdx + 1) % GAP;

    // 3. Scale Features
    float x[5];
    x[0] = 1.0; // Bias
    x[1] = (dLx - mu[0]) / sigma[0];
    x[2] = (dLy - mu[1]) / sigma[1];
    x[3] = (dLz - mu[2]) / sigma[2];
    x[4] = (dLMag - mu[3]) / sigma[3];

    // 4. Score and Classify
    float scores[3] = {0, 0, 0};
    for (int k = 0; k < 3; k++) {
        for (int j = 0; j < 5; j++) {
            scores[k] += x[j] * theta[k][j];
        }
    }

    //0: Static, 1: Opening, 2: Closing
    if (scores[0] > scores[1] && scores[0] > scores[2]) return 0;
    if (scores[1] > scores[2]) return 1;
    return 2;
}