#pragma once

#include <Arduino.h>
#include <BLEDevice.h>
#include <queue>

namespace CustomBLEClient
{
	typedef std::function<void(String)> ReadCallback;
	typedef std::function<String()> WriteCallback;

	struct Config
	{
		unsigned long msDelayBetweenCommunicationAttempts = 100;
		BLEUUID gatewayService;
		BLEUUID gatewayCharacteristic;
		ReadCallback  readCallback  = nullptr;
		WriteCallback writeCallback = nullptr;
	};

	struct State
	{
		bool                     isScanning             =   false;
		bool                     wantsToConnectToServer =   false;
		bool                     isConnectedToServer    =   false;
		BLEClient               *client                 = nullptr;
		BLEAdvertisedDevice     *serverDevice           = nullptr;
		BLERemoteService        *serverService          = nullptr;
		BLERemoteCharacteristic *serverCharacteristic   = nullptr;
	};

	extern Config config;

	// Outgoing message buffer API
	void enqueueMessage(const String &msg);
	bool hasPendingMessages();
	String getNextMessage();

	void setup();
	void loop();
}