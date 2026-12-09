#include <WiFi.h>
#include <PubSubClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

const char* ssid         = "POCO";     
const char* password     = "GusdeSaskara"; 

// --- KONFIGURASI MQTT SERVER ---
const char* mqtt_broker  = "10.166.194.32"; // IP Laptop saat ini
const int mqtt_port      = 1883;
const char* mqtt_client_id = "ESP32_NodeA_Gate"; 

// Autentikasi dinonaktifkan untuk broker lokal
// const char* mqtt_user    = "myiot";
// const char* mqtt_pass    = "12345678";

const char* topic_slot1  = "parking/slot1";
const char* topic_slot2  = "parking/slot2";
const char* topic_gate   = "parking/gate";

#define IR_MASUK_PIN  33     
#define IR_KELUAR_PIN 13     
#define SS_PIN        5      
#define RST_PIN       15     
#define SCK_PIN       18
#define MISO_PIN      19
#define MOSI_PIN      23
#define TRIG_PIN_1    12
#define ECHO_PIN_1    14
#define TRIG_PIN_2    27
#define ECHO_PIN_2    26

const int threshold_jarak = 10; 

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2); 
WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastSensorCheck = 0;
const long intervalSensor     = 2000; 
bool slot1_terisi = false;
bool slot2_terisi = false;

void setupWiFi() {
  delay(10);
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung.");
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT Broker...");
    
    if (client.connect(mqtt_client_id)) {
      Serial.println("Berhasil!");
      client.publish(topic_gate, "SYS_ONLINE");
    } else {
      Serial.print("Gagal, status=");
      Serial.print(client.state());
      Serial.println(". Coba lagi dalam 5 detik.");
      delay(5000); 
    }
  }
}

long bacaUltrasonik(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return (pulseIn(echoPin, HIGH, 30000) * 0.034 / 2);
}

void updateLCDStandby() {
  lcd.clear(); lcd.setCursor(0, 0);
  String line1 = "S1:" + String(slot1_terisi ? "ISI " : "KOSG") + 
                 " | S2:" + String(slot2_terisi ? "ISI " : "KOSG");
  lcd.print(line1);
  lcd.setCursor(0, 1); lcd.print("Tap / Scan IR..");
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_MASUK_PIN, INPUT_PULLUP);
  pinMode(IR_KELUAR_PIN, INPUT_PULLUP);
  pinMode(TRIG_PIN_1, OUTPUT); pinMode(ECHO_PIN_1, INPUT);
  pinMode(TRIG_PIN_2, OUTPUT); pinMode(ECHO_PIN_2, INPUT);

  Wire.begin(); 
  lcd.init(); lcd.backlight();
  lcd.print("Sistem Parkir");

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN); 
  mfrc522.PCD_Init();
  
  setupWiFi();
  client.setServer(mqtt_broker, mqtt_port);
  updateLCDStandby();
}

void loop() {
  if (!client.connected()) reconnectMQTT();
  client.loop();

  unsigned long currentMillis = millis();

  // 1. MONITORING SLOT
  if (currentMillis - lastSensorCheck >= intervalSensor) {
    lastSensorCheck = currentMillis;
    long j1 = bacaUltrasonik(TRIG_PIN_1, ECHO_PIN_1);
    long j2 = bacaUltrasonik(TRIG_PIN_2, ECHO_PIN_2);

    bool s1_now = (j1 < threshold_jarak && j1 > 0);
    bool s2_now = (j2 < threshold_jarak && j2 > 0);

    if (s1_now != slot1_terisi) {
      slot1_terisi = s1_now;
      client.publish(topic_slot1, slot1_terisi ? "TERISI" : "KOSONG");
      updateLCDStandby();
    }
    if (s2_now != slot2_terisi) {
      slot2_terisi = s2_now;
      client.publish(topic_slot2, slot2_terisi ? "TERISI" : "KOSONG");
      updateLCDStandby();
    }
  }

  // 2. GERBANG MASUK
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    client.publish(topic_gate, "IN_GATE_OPEN");
    lcd.clear(); lcd.print("Akses Berhasil!"); lcd.setCursor(0, 1); lcd.print("Silakan Masuk");
    
    unsigned long startTime = millis();
    bool mobilMasuk = false;

    while (millis() - startTime < 10000) {
      client.loop();
      if (digitalRead(IR_MASUK_PIN) == LOW) { mobilMasuk = true; break; }
      delay(50);
    }

    if (mobilMasuk) {
      unsigned long timeClear = millis();
      bool isClear = false;
      while (!isClear) {
        client.loop(); 
        if (digitalRead(IR_MASUK_PIN) == LOW) timeClear = millis(); 
        else if (millis() - timeClear > 2000) isClear = true; 
        delay(50);
      }
    }

    client.publish(topic_gate, "IN_GATE_CLOSE");
    updateLCDStandby();
    mfrc522.PICC_HaltA(); 
  }

  // 3. GERBANG KELUAR
  if (digitalRead(IR_KELUAR_PIN) == LOW) { 
    client.publish(topic_gate, "OUT_GATE_OPEN");
    lcd.clear(); lcd.print("Hati-Hati!"); lcd.setCursor(0, 1); lcd.print("Silakan Keluar");

    unsigned long timeClear = millis();
    bool isClear = false;
    while (!isClear) {
      client.loop(); 
      if (digitalRead(IR_KELUAR_PIN) == LOW) timeClear = millis(); 
      else if (millis() - timeClear > 2000) isClear = true; 
      delay(50);
    }
    
    client.publish(topic_gate, "OUT_GATE_CLOSE");
    updateLCDStandby();
  }
}