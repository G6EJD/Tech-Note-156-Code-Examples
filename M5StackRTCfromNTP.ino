#define WIFI_SSID "your WiFi SSID"
#define WIFI_PASSWORD "your WiFi password"

#include <WiFi.h>
#include <esp_sntp.h>
#include <M5Unified.h>

#define TZ "GMT0BST,M3.5.0/01,M10.5.0/02"
#define NTP_SERVER1 "pool.ntp.org"
#define NTP_SERVER2 "1pool.ntp.org"

void setup() {
  M5.begin();
  Serial.begin(115200);
  if (!M5.Rtc.isEnabled()) Serial.println("RTC not found");
  else Serial.println("RTC found");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi connected");

  configTzTime(TZ, NTP_SERVER1, NTP_SERVER2);
  while (sntp_get_sync_status() != SNTP_SYNC_STATUS_COMPLETED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nNTP connected");
  time_t t = time(nullptr) + 1;  // Advance one second
  while (t > time(nullptr))
    ;  // Synchronisation of seconds
  M5.Rtc.setDateTime(localtime(&t));
  delay(1000);
}

void loop() {
  auto dt = M5.Rtc.getDateTime();
  Serial.printf("RTC: \n%04d/%02d/%02d(%s)  %02d:%02d:%02d", dt.date.date, dt.date.month, dt.date.year, dt.date.weekDay, dt.time.hours, dt.time.minutes, dt.time.seconds);
  Serial.println(dt.time.hours);
  int hour = dt.time.hours;
  Serial.println("The time = " + String(dt.time.hours) + ":" + String(dt.time.minutes) + ":" + String(dt.time.seconds));
  Serial.println("The date = " + String(dt.date.date) + "/" + String(dt.date.month) + "/" + String(dt.date.year));

  // A better format output with leading zeros eg. 9:23:1 becomes 09:23:01
  Serial.println("The time = " + String(dt.time.hours < 10 ? "0" : "") + String(dt.time.hours) + ":" + String(dt.time.minutes < 10 ? "0" : "") + String(dt.time.minutes) + ":" + String(dt.time.seconds < 10 ? "0" : "") + String(dt.time.seconds));
  Serial.println("The date = " + String(dt.date.date < 10 ? "0" : "") + String(dt.date.date) + "/" + String(dt.date.month < 10 ? "0" : "") + String(dt.date.month) + "/" + String(dt.date.year));
}
