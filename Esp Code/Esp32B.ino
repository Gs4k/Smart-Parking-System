#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

const char* ssid         = "POCO";     
const char* password     = "GusdeSaskara"; 

// --- KONFIGURASI MQTT SERVER ---
const char* mqtt_broker  = "10.166.194.32"; // IP Laptop saat ini disamakan dengan ESP A
const int mqtt_port      = 1883;
const char* mqtt_client_id = "ESP32_NodeB_Gate"; 

// Autentikasi dinonaktifkan untuk broker lokal
// const char* mqtt_user    = "myiot";
// const char* mqtt_pass    = "12345678";

const char* topic_gate   = "parking/gate";

#define SERVO_MASUK_PIN  26  
#define SERVO_KELUAR_PIN 27  
#define BUZZER_PIN       25  

Servo servoMasuk;
Servo servoKeluar;
WiFiClient espClient;
PubSubClient client(espClient);

void nadaAksesDiterima() {
  tone(BUZZER_PIN, 1200); delay(150); 
  tone(BUZZER_PIN, 2500); delay(250); 
  noTone(BUZZER_PIN); 
}

void callback(char* topic, byte* payload, unsigned int length) {
  String pesan = "";
  for (int i = 0; i < length; i++) pesan += (char)payload[i];
  pesan.trim(); 
  
  if (pesan == "IN_GATE_OPEN") { 
    servoMasuk.write(90); 
    nadaAksesDiterima(); 
  } 
  else if (pesan == "IN_GATE_CLOSE") { 
    servoMasuk.write(0); 
  }
  else if (pesan == "OUT_GATE_OPEN") { 
    servoKeluar.write(90); 
    nadaAksesDiterima(); 
  }
  else if (pesan == "OUT_GATE_CLOSE") { 
    servoKeluar.write(0); 
  }
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT Broker...");
    
    if (client.connect(mqtt_client_id)) {
      Serial.println("Berhasil!");
      client.subscribe(topic_gate); 
    } else {
      Serial.print("Gagal, status=");
      Serial.print(client.state());
      Serial.println(". Coba lagi dalam 5 detik.");
      delay(5000); 
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  servoMasuk.attach(SERVO_MASUK_PIN);
  servoKeluar.attach(SERVO_KELUAR_PIN);
  servoMasuk.write(0);  
  servoKeluar.write(0); 
  
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung.");
  
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback); 
}

void loop() {
  if (!client.connected()) reconnectMQTT();
  client.loop(); 
}