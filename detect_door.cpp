#include "ml_utils.h"

float prevBx = 0, prevBy = 0, prevBz = 0;
bool firstRun = true;

// Use the Mu, Sigma, and Theta from the MATLAB output above
const float mu[4] = {-0.002731, -0.007101, -0.013547, 3.152416}; 
const float sigma[4] = {2.496953, 1.478660, 2.544968, 2.225611};
const float theta[3][5] = {{1.4259, -0.0307, -0.0171, 0.0082, 1.0380},
                            {-0.7740, -0.7094, 0.4026, 0.9950, -0.3757},
                            {-0.6519, 0.7401, -0.3855, -1.0031, -0.6622}}; // 5 columns because of Bias + 4 features

int detectDoor(ICM_20948_I2C *sensor) {

    float bx = sensor->magX();
    float by = sensor->magY();
    float bz = sensor->magZ();

    if (firstRun) {
        prevBx = bx; prevBy = by; prevBz = bz;
        firstRun = false;
        return 0; 
    }

    // 1. Calculate Deltas
    float dBx = bx - prevBx;
    float dBy = by - prevBy;
    float dBz = bz - prevBz;
    float dMag = sqrt(dBx*dBx + dBy*dBy + dBz*dBz);

    // 2. Update Previous for next loop
    prevBx = bx; prevBy = by; prevBz = bz;

    // 3. Scale Features
    float x[5];
    x[0] = 1.0; // Bias
    x[1] = (dBx - mu[0]) / sigma[0];
    x[2] = (dBy - mu[1]) / sigma[1];
    x[3] = (dBz - mu[2]) / sigma[2];
    x[4] = (dMag - mu[3]) / sigma[3];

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