#include <Arduino.h>
#include <NimBLEDevice.h>

// BLE scan values are in 0.625 ms units.
// Keep the window <= the interval.
static constexpr uint16_t SCAN_INTERVAL = 160; // 100 ms
static constexpr uint16_t SCAN_WINDOW = 80;    // 50 ms
static constexpr uint32_t REPORT_EVERY_MS = 10000;

class ScanEvents final : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice* device) override {
    const int rssi = device->getRSSI();
    const bool hasName = device->haveName();
    String name = hasName ? String(device->getName().c_str()) : String("");

    // Emit one JSON object per line. Addresses and raw payloads are omitted.
    name.replace("\\", "\\\\");
    name.replace("\"", "\\\"");
    name.replace("\n", " ");
    name.replace("\r", " ");

    Serial.print("{\"type\":\"ble_advertisement\",\"rssi\":");
    Serial.print(rssi);
    Serial.print(",\"has_name\":");
    Serial.print(hasName ? "true" : "false");
    Serial.print(",\"name\":\"");
    Serial.print(name);
    Serial.print("\",\"timestamp_ms\":");
    Serial.print(millis());
    Serial.println("}");
  }
};

static ScanEvents scanEvents;
static uint32_t lastReport = 0;

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("{\"type\":\"status\",\"state\":\"starting\"}");

  NimBLEDevice::init("");
  NimBLEScan* scan = NimBLEDevice::getScan();
  scan->setAdvertisedDeviceCallbacks(&scanEvents, true);
  scan->setActiveScan(false); // receive-only passive scan
  scan->setInterval(SCAN_INTERVAL);
  scan->setWindow(SCAN_WINDOW);
  scan->start(0, nullptr, false);

  Serial.println("{\"type\":\"status\",\"state\":\"scanning\",\"mode\":\"passive\"}");
}

void loop() {
  const uint32_t now = millis();
  if (now - lastReport >= REPORT_EVERY_MS) {
    lastReport = now;
    Serial.println("{\"type\":\"heartbeat\",\"state\":\"scanning\"}");
  }
  delay(20);
}
