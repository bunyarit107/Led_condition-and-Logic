#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

// --- 1. กำหนดขา Pin ---
#define DHTPIN 2        
#define DHTTYPE    DHT11     

#define LED_GREEN D6    // ขา LED สีเขียว
#define LED_RED   D7    // ขา LED สีแดง

DHT_Unified dht(DHTPIN, DHTTYPE);

uint32_t delayMS;

void setup() {
  Serial.begin(115200);
  
  // --- 2. ตั้งค่าขา LED ---
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  // Initialize device.
  dht.begin();
  Serial.println(F("DHTxx Unified Sensor System Starting..."));
  
  // Print temperature sensor details.
  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  // (ส่วนแสดงรายละเอียดเซ็นเซอร์เดิม คงไว้ตามที่คุณให้มา)
  Serial.println(F("------------------------------------"));
  Serial.println(F("Temperature Sensor"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("°C"));
  Serial.println(F("------------------------------------"));

  // Set delay between sensor readings based on sensor details.
  delayMS = sensor.min_delay / 1000;
  if(delayMS < 1000) delayMS = 1000; // ป้องกันอ่านเร็วเกินไป อย่างน้อย 1 วิ
}

void loop() {
  // Delay between measurements.
  delay(delayMS);
  
  // Get temperature event and print its value.
  sensors_event_t event;
  dht.temperature().getEvent(&event);
  
  if (isnan(event.temperature)) {
    Serial.println(F("Error reading temperature!"));
  }
  else {
    // แสดงค่าอุณหภูมิปกติ
    Serial.print(F("Temperature: "));
    Serial.print(event.temperature);
    Serial.println(F("°C"));

    // --- 3. เพิ่มเงื่อนไข Logic ตามโจทย์ ---
    
    if (event.temperature > 30) {
      // >> สถานะแจ้งเตือน (Alert) <<
      digitalWrite(LED_RED, HIGH);   // ไฟแดงติด
      digitalWrite(LED_GREEN, LOW);  // ไฟเขียวดับ
      Serial.println(F(">> WARNING: High Temp!")); // แสดงข้อความเตือน
      
    } else {
      // >> สถานะปกติ (Normal) <<
      digitalWrite(LED_RED, LOW);    // ไฟแดงดับ
      digitalWrite(LED_GREEN, HIGH); // ไฟเขียวติด
    }
    // -------------------------------------
  }
  
  // (ส่วนอ่านความชื้นคงไว้เหมือนเดิม)
  dht.humidity().getEvent(&event);
  if (isnan(event.relative_humidity)) {
    Serial.println(F("Error reading humidity!"));
  }
  else {
    Serial.print(F("Humidity: "));
    Serial.print(event.relative_humidity);
    Serial.println(F("%"));
  }
  
  Serial.println(F("------------------------------------"));
}