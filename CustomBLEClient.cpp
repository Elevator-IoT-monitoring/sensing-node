#include "CustomBLEClient.hpp"

CustomBLEClient::Config CustomBLEClient::config;

static CustomBLEClient::State state;

static void log(String message)
{
	Serial.printf("[%lu] (CustomBLEClient) %s\n", millis(), message.c_str());
}

static void scanStart()
{
	state.isScanning = true;
	BLEDevice::getScan()->start(0, nullptr, false); // non-blocking
}

static void scanStop()
{
	state.isScanning = false;
	BLEDevice::getScan()->stop();
	BLEDevice::getScan()->clearResults();
}

struct CustomClientCallbacks : public BLEClientCallbacks
{
	void onConnect(BLEClient *client)
	{
		state.isConnectedToServer = true;
		log("Connected to server.");
	}

	void onDisconnect(BLEClient *client)
	{
		state.isConnectedToServer = false;
		delete state.serverDevice;
		log("Disconnected from server.");
	}
};

struct CustomAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks
{
	void onResult(BLEAdvertisedDevice advertisedDevice)
	{
		log(String("Found device service: ") + String(advertisedDevice.getServiceUUID().toString().c_str()));

		if (advertisedDevice.haveServiceUUID() && advertisedDevice.getServiceUUID().equals(CustomBLEClient::config.gatewayService))
		{
			scanStop();
			state.serverDevice = new BLEAdvertisedDevice(advertisedDevice);
			state.wantsToConnectToServer = true;
		}
	}
};

bool communicateWithServer()
{
	state.serverService = state.client->getService(CustomBLEClient::config.gatewayService);
	if (!state.serverService)
	{
		log("Remote service not found.");
		return false;
	}

	state.serverCharacteristic = state.serverService->getCharacteristic(CustomBLEClient::config.gatewayCharacteristic);
	if (!state.serverCharacteristic)
	{
		log("Remote characteristic not found.");
		return false;
	}

	if (state.serverCharacteristic->canRead())
	{
		if (CustomBLEClient::config.readCallback)
		{
			CustomBLEClient::config.readCallback(state.serverCharacteristic->readValue().c_str());
		}
	}

	if (state.serverCharacteristic->canWrite())
	{
		if (CustomBLEClient::config.writeCallback)
		{
			String message = CustomBLEClient::config.writeCallback();
			state.serverCharacteristic->writeValue(message.c_str(), message.length());
		}
	}

	return true;
}

void CustomBLEClient::setup()
{
	BLEDevice::init("");
	BLEDevice::getScan()->setAdvertisedDeviceCallbacks(new CustomAdvertisedDeviceCallbacks());
	BLEDevice::getScan()->setActiveScan(true);

	state.client = BLEDevice::createClient();
	state.client->setClientCallbacks(new CustomClientCallbacks());
}

void CustomBLEClient::loop()
{
	static unsigned long timestamp = 0;
	unsigned long elapsed = millis() - timestamp;
	if (elapsed < config.msDelayBetweenCommunicationAttempts) return;
	timestamp = millis();

	if (state.wantsToConnectToServer)
	{
		state.wantsToConnectToServer = false;
		state.client->connect(state.serverDevice);
	}

	if (state.isConnectedToServer)
	{
		log("Connected to server!");
		communicateWithServer();
	}
	else
	{
		log("Not connected to server...");

		if (!state.isScanning)
		{
			scanStart();
		}
	}
}