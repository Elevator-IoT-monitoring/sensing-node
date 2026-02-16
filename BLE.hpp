#pragma once

#include <Arduino.h>

namespace BLE
{
	typedef std::function<void(String)> ReadCallback;
	typedef std::function<String()> WriteCallback;

	struct Config
	{
		ReadCallback  readCallback  = nullptr;
		WriteCallback writeCallback = nullptr;
	};

	extern Config config;

	void setup();
	void loop();
}