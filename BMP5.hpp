#pragma once

#include <SparkFun_BMP581_Arduino_Library.h>
#include "dsplp_io.h"

namespace BMP5
{
	typedef bmp5_sensor_data Data;

	void setup();
	Data read(bool *error);
	Data read();
}