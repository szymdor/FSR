#include <ArduinoBLE.h>

BLEService fsrService("15"); // Sensor
//Alternatywa: 1815 - Automation I/O Service

BLECharacteristic fsrReading("540", BLERead | BLENotify, 2); //Generic Sensor
//Alternatywa: 2A58 - Analog Input 

const int fsrPin = 34;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  pinMode(fsrPin, INPUT);

  if (!BLE.begin()) {
    while (1);
  }

  BLE.setLocalName("FSR");
  BLE.setAdvertisedService(fsrService);

  fsrService.addCharacteristic(fsrReading);

  BLE.addService(fsrService);

  BLE.advertise();
}

void loop() {
  BLEDevice central = BLE.central();

  if (central) {
    while (central.connected()) {
      uint16_t currentValue = analogRead(fsrPin);
      uint8_t splitValue [2];
      splitValue[0] = currentValue >> 8;
      splitValue[1] = currentValue;
      fsrReading.writeValue(splitValue,2);
      //Serial.println(currentValue);
    }
  }
}