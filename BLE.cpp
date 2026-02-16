#include "BLE.hpp"

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

static BLEUUID UUID_GATEWAY_SERVICE       ("beefbeef-beef-beef-beef-beefbeefbeef");
static BLEUUID UUID_GATEWAY_CHARACTERISTIC("12341234-1234-1234-1234-123412341234");

BLEScan                 *scanner              = nullptr;
BLEClient               *client               = nullptr;
BLEAdvertisedDevice     *serverDevice         = nullptr;
BLERemoteService        *serverService        = nullptr;
BLERemoteCharacteristic *serverCharacteristic = nullptr;

BLE::Config BLE::config;

struct CustomClientCallbacks : public BLEClientCallbacks
{
	void onConnect(BLEClient *pclient)
	{
	}

	void onDisconnect(BLEClient *pclient)
	{
		serverDevice = nullptr;
	}
};

struct CustomAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks
{
	void onResult(BLEAdvertisedDevice advertisedDevice)
	{
		if (advertisedDevice.haveServiceUUID() && advertisedDevice.getServiceUUID().equals(UUID_GATEWAY_SERVICE))
		{
			serverDevice = new BLEAdvertisedDevice(advertisedDevice);
			scanner->stop();
			scanner->clearResults();
		}
	}
};

void connectToServer()
{
	if (!client->connect(serverDevice))
	{
		Serial.printf("Could not connect to server.\n");
	}
}

bool communicateWithServer()
{
	serverService = client->getService(UUID_GATEWAY_SERVICE);
	if (!serverService)
	{
		Serial.printf("Remote service not found.\n");
		return false;
	}

	serverCharacteristic = serverService->getCharacteristic(UUID_GATEWAY_CHARACTERISTIC);
	if (!serverCharacteristic)
	{
		Serial.printf("Remote characteristic not found.\n");
		return false;
	}

	if (serverCharacteristic->canRead())
	{
		if (BLE::config.readCallback)
		{
			BLE::config.readCallback(serverCharacteristic->readValue().c_str());
		}
	}

	if (serverCharacteristic->canWrite())
	{
		if (BLE::config.writeCallback)
		{
			String message = BLE::config.writeCallback();
			serverCharacteristic->writeValue(message.c_str(), message.length());
		}
	}

	return true;
}

void BLE::setup()
{
	BLEDevice::init("");
	scanner = BLEDevice::getScan();
	scanner->setAdvertisedDeviceCallbacks(new CustomAdvertisedDeviceCallbacks());
	scanner->setActiveScan(true);

	client = BLEDevice::createClient();
	client->setClientCallbacks(new CustomClientCallbacks());
}

void BLE::loop()
{
	#define BLE_LOOP_DELAY_MS 1000

	static unsigned long timestamp = millis();

	unsigned long elapsed = millis() - timestamp;

	if (elapsed < BLE_LOOP_DELAY_MS) return;

	timestamp = millis();

	if (serverDevice)
	{
		if (client && client->isConnected())
		{
			communicateWithServer();
		}
		else
		{
			connectToServer();
		}
	}
	else
	{
		Serial.printf("[%lu] Starting scanner.\n", millis());
		scanner->start(5);
	}
}