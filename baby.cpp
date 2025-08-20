Shahriar Marjan🇧🇩🇵🇸, [8/20/2025 9:19 AM]
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ESP32Servo.h>
#include <DHT.h>
#include <time.h>

// ===== WiFi & Telegram Config =====
const char* ssid = "Shahriar";
const char* password = "shahriar5126";
const char* botToken = "8162210014:AAF9EnvBpT30G7i8AE_VPz84QAdRmabrNPo";
String chat_id = "5007721002";

WiFiClientSecure client;
UniversalTelegramBot bot(botToken, client);

// ===== Pin Config =====
#define SOUND_PIN 34     // Sound Sensor
#define SOIL_PIN 35      // Moisture Sensor
#define DHTPIN 5         // DHT11 Sensor
#define SERVO_PIN 14     // Servo Motor

// ===== Thresholds & Timing =====
const int cryThreshold = 500;
const int wetThreshold = 2000;
const unsigned long cryCooldown = 40000;
const unsigned long swingDuration = 30000;
const unsigned long checkInterval = 2000;

unsigned long lastCheck = 0;
unsigned long lastCryTime = 0;
bool wetSent = false;
bool envSent = false;

// ===== Servo & DHT Setup =====
Servo myServo;
DHT dht(DHTPIN, DHT11);

// ===== Time Setup =====
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 6 * 3600;
const int daylightOffset_sec = 0;

// ===== Cry History Storage (max 10 times) =====
String cryHistory[10];
int cryCount = 0;

String getTimeString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "Unknown time";
  char buffer[30];
  strftime(buffer, sizeof(buffer), "%d/%m %H:%M:%S", &timeinfo);
  return String(buffer);
}

void addToCryHistory(String timeStr) {
  // Shift older entries to make space at the top
  for (int i = 9; i > 0; i--) {
    cryHistory[i] = cryHistory[i - 1];
  }
  cryHistory[0] = timeStr;
  if (cryCount < 10) cryCount++;
}

String getCryHistoryString() {
  String history = "📜 Last 10 Cry Times:\n";
  for (int i = 0; i < cryCount; i++) {
    history += String(i + 1) + ". " + cryHistory[i] + "\n";
  }
  return history;
}

void setup() {
  Serial.begin(115200);
  pinMode(SOUND_PIN, INPUT);
  pinMode(SOIL_PIN, INPUT);
  dht.begin();
  myServo.attach(SERVO_PIN);
  myServo.write(0);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi Connected");
  client.setInsecure();

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    Serial.println("⏳ Waiting for NTP time sync...");
    delay(1000);
  }
  Serial.println("✅ Time synchronized!");

  bot.sendMessage(chat_id, "🟢 Baby Monitoring System is ON", "");
  Serial.println("🟢 Baby Monitoring System is ON");
}

void loop() {
  unsigned long now = millis();
  if (now - lastCheck < checkInterval) return;
  lastCheck = now;

  // ==== Cry Detection ====
  if (now - lastCryTime > cryCooldown) {
    int soundVal = analogRead(SOUND_PIN);
    Serial.print("🔊 Sound Level: ");
    Serial.println(soundVal);

    if (soundVal > cryThreshold) {
      String timeStr = getTimeString();
      addToCryHistory(timeStr);

      String msg = "😢 Baby is crying!\n🕒 Time: " + timeStr + "\n\n" + getCryHistoryString();
      bot.sendMessage(chat_id, msg, "");
      Serial.println(msg);

      unsigned long swingStart = millis();
      while (millis() - swingStart < swingDuration) {
        for (int pos = 0; pos <= 30; pos++) {
          myServo.write(pos);
          delay(15);
        }
        for (int pos = 30; pos >= 0; pos--) {
          myServo.write(pos);
          delay(15);
        }
      }
      myServo.write(0);
      Serial.println("✅ Swinging stopped.");
      bot.sendMessage(chat_id, "✅ Cradle swinging stopped.", "");

      lastCryTime = millis();
    }
  } else {
    unsigned long timeLeft = (cryCooldown - (now - lastCryTime)) / 1000;
    Serial.printf("⏸️ Cry detection paused (cooldown)... %lus left\n", timeLeft);
  }

Shahriar Marjan🇧🇩🇵🇸, [8/20/2025 9:19 AM]
// ==== Diaper Moisture ====
  int wetVal = analogRead(SOIL_PIN);
  Serial.print("💧 Moisture: ");
  Serial.println(wetVal);
  if (wetVal < wetThreshold && !wetSent) {
    bot.sendMessage(chat_id, "💧 Baby's diaper might be wet!", "");
    Serial.println("💧 Alert: Baby's diaper might be wet!");
    wetSent = true;
  }
  if (wetVal > wetThreshold + 300) {
    wetSent = false;
  }

  // ==== Temperature & Humidity ====
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (!isnan(temp) && !isnan(hum)) {
    Serial.printf("🌡 Temp: %.1f °C, 💨 Humidity: %.1f %%\n", temp, hum);

    if ((temp < 18.0  temp > 34.0  hum < 30.0 || hum > 80.0) && !envSent) {
      String msg = "⚠️ Environment Alert!\n🌡 Temp: " + String(temp, 1) +
                   " °C\n💨 Humidity: " + String(hum, 1) + " %";
      bot.sendMessage(chat_id, msg, "");
      Serial.println(msg);
      envSent = true;
    }
    if (temp >= 18.0 && temp <= 34.0 && hum >= 30.0 && hum <= 80.0) {
      envSent = false;
    }
  } else {
    Serial.println("❌ Failed to read DHT11 sensor!");
  }
}