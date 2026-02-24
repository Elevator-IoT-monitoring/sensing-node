#include "ml_utils.h"

const float mu[3] = {4.5176, 24.5754, 74.5300};
const float sigma[3] = {7.4138, 4.9183, 9.6819};
const float theta[3][4] = { {0.8972, -0.0019, -0.2108, 0.0706},
                            {-0.5614, -0.0982, 0.1471, 0.0242},
                            {-0.3358, 0.1000, 0.0637, -0.0948} };

int detectDoor(ICM_20948_I2C *sensor) {

    float rawBx = sensor->magX();
    float rawBy = sensor->magY();
    float rawBz = sensor->magZ();

    //Scale the incoming data
    float x[4];
    x[0] = 1.0; //bias term
    x[1] = (rawBx - mu[0]) / sigma[0];
    x[2] = (rawBy - mu[1]) / sigma[1];
    x[3] = (rawBz - mu[2]) / sigma[2];

    //Compute Dot Product (Scores)
    float scores[3] = {0, 0, 0};
    for (int k = 0; k < 3; k++) {
        for (int j = 0; j < 4; j++) {
            scores[k] += x[j] * theta[k][j];
        }
    }

    //0: Static, 1: Opening, 2: Closing
    int prediction = 0;
    if (scores[1] > scores[0] && scores[1] > scores[2]){
        prediction = 1;
    } 
    else if (scores[2] > scores[0] && scores[2] > scores[1]){
        prediction = 2;
    }

    return prediction;
}