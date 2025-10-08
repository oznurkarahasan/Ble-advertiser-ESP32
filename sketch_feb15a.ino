#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-ba0987654321"

void setup() {
  Serial.begin(115200);
  Serial.println("BLE başlatılıyor...");

  // BLE cihaz ismi
  BLEDevice::init("Esp1");

  // Server oluştur
  BLEServer *pServer = BLEDevice::createServer();

  // Servis oluştur
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // 🔹 BLE güç ayarı (dBm cinsinden) 
  BLEDevice::setPower(ESP_PWR_LVL_N0); // 0 dBm // Diğer güç seviyeleri: 
  // ESP_PWR_LVL_N12 -> -12 dBm 
  // ESP_PWR_LVL_N9 -> -9 dBm 
  // ESP_PWR_LVL_N6 -> -6 dBm 
  // ESP_PWR_LVL_N3 -> -3 dBm 
  // ESP_PWR_LVL_N0 -> 0 dBm (varsayılan) 
  // ESP_PWR_LVL_P3 -> +3 dBm 
  // ESP_PWR_LVL_P6 -> +6 dBm 
  // ESP_PWR_LVL_P9 -> +9 dBm (maksimum)

  // Karakteristik oluştur
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE
                                       );

  // Başlangıç değeri
  pCharacteristic->setValue("Merhaba BLE!");

  // Servisi başlat
  pService->start();

  // Reklam (advertising) ayarları
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  BLEDevice::startAdvertising();

  Serial.println("BLE cihaz reklam yapıyor, telefondan görebilirsin!");
}

void loop() {
  delay(2000);
}
