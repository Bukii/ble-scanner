#include <NimBLEDevice.h>

static NimBLEScan* pScan = nullptr;

class ScanCallbacks : public NimBLEScanCallbacks {
  void onDiscovered(const NimBLEAdvertisedDevice* device) override {
    Serial.printf("%-26s [%s] type=%d  %4d dBm\n",
                  device->getName().length() > 0
                    ? device->getName().c_str()
                    : "(unnamed)",
                  device->getAddress().toString().c_str(),
                  device->getAddress().getType(),
                  device->getRSSI());
  }
};

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n[BOOT] BLE Scanner");
  Serial.println("NAME                       MAC                  TYPE  RSSI");
  Serial.println("------------------------------------------------------------");

  NimBLEDevice::init("BLE-Scanner");
  pScan = NimBLEDevice::getScan();
  pScan->setScanCallbacks(new ScanCallbacks());
  pScan->setActiveScan(true);
  pScan->setInterval(100);
  pScan->setWindow(99);
  pScan->setMaxResults(0);
  pScan->start(0, false);
}

void loop() {
  delay(1000);
}
