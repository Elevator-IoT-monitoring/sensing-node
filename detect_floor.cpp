#include <float.h>
#include <math.h>
#include "ml_utils.h"

#define NOF_FLOORS 6

float floor_centers[NOF_FLOORS] = { -20.18604487844277f, 57.19137754397525f, -90.64842007974221f, -56.80397232645191f, 14.158924887233297f, 96.28813485342835f };
int floor_mapping[NOF_FLOORS] = { 5, 3, 7, 6, 4, 2 };

int detect_floor(float pressure)
{
    float best_dist = FLT_MAX;
    int best_i = 0;

    for (int i = 0; i < NOF_FLOORS; i++)
    {
        float d = fabs(pressure - floor_centers[i]);
        if (d < best_dist)
        {
            best_dist = d;
            best_i = i;
        }
    }

    return floor_mapping[best_i];
}