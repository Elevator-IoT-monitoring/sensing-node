#pragma once

#include "ICM_20948.h"
#include "dsplp_io.h"

namespace ICM
{

	void setup();
	ICM_20948_I2C* read(bool *error);
	ICM_20948_I2C* read();
	void printFormattedFloat(float val, uint8_t leading, uint8_t decimals);
	void printScaledAG(ICM_20948_I2C *sensor);
}