#include "BMP5.hpp"

static BMP581 pressureSensor;


void BMP5::setup()
{
	pressureSensor.beginI2C(BMP581_I2C_ADDRESS_DEFAULT);
}

BMP5::Data BMP5::read(bool *error)
{
	Data data = { 0, 0 };
	int8_t status = pressureSensor.getSensorData(&data);
	*error = (status != BMP5_OK);
	return data;
}

BMP5::Data BMP5::read()
{
	bool error;
	return read(&error);
}