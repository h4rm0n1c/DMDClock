#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <DNSServer.h>
#include <ESP8266WebServer.h>
#include <WiFiManager.h>
#include <time.h>
#include <SPI.h>
#include <DMD2.h>
#include <Wendy3x5.h>
#include <Ticker.h>

int timezone = 8;
int dst = 0;

SPIDMD dmd(1, 1);

Ticker dmdconduit;

void updateDMD();

void setup() {
  Serial.begin(115200);

  WiFiManager wifiManager;

  //wifiManager.resetSettings();

  wifiManager.autoConnect();

  dmd.setBrightness(8);
  dmd.selectFont(Wendy3x5);
  dmd.begin();
  dmd.drawString(0, 0, "Config");

  dmd.clearScreen();
  dmd.drawString(0, 0, "NTP");

  configTime(timezone * 3600, dst, "au.pool.ntp.org", "ntp.per.nml.csiro.au");

  while (!time(nullptr)) {
    yield();
  }
  dmd.clearScreen();

  dmdconduit.attach_ms(500, updateDMD);
}

void drawTime(time_t now) { //now in unix time (seconds since Jan 1 1970, UTC)
  char topLine[9];
  char botLine[9];

  struct tm * timeinfo;

  timeinfo = localtime(&now);

  sprintf(topLine, "%02d:%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
  sprintf(botLine, "%02d/%02d/%02d", timeinfo->tm_mday, timeinfo->tm_mon+1, (timeinfo->tm_year % 100));

  dmd.drawString(0, 2, topLine);
  dmd.drawString(0, 9, botLine);
}

void updateBrightness() {
  int sensorValue = analogRead(A0);

  int sensorAdjusted = sensorValue * (60 / 1023.0);

  Serial.printf("A0 Raw Value: %d\n",sensorAdjusted);
  dmd.setBrightness(sensorAdjusted);
}

void updateDMD() {
  drawTime(time(nullptr));
  updateBrightness();
}

void loop() {

}
