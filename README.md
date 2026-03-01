# sensing-node

**Hardware:**
- BMP581 pressure sensor (I²C) - floor detection
- ICM-20948 9DoF IMU (I²C) - acceleration, gyroscope, magnetometer
- Temperature sensor

**Firmware (Arduino/C++):**
- Local ML anomaly detection (Gaussian models, online mean updates)
- Computes `deviation` for detected anomalies
- BLE client → sends JSON to gateway (queued, ACK-based)
- K-means floor classification (uses gateway pressure reference)

**Key repos/files:**
- `sensor_ble_client` - BLE communication
- `sensor_ml_models` - Edge anomaly models
- Data collection → offline model training
