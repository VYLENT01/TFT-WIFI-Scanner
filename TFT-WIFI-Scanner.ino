#include <WiFi.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// TFT Pins
#define TFT_CS    10
#define TFT_DC     9
#define TFT_RST    8

#define TFT_MOSI  11
#define TFT_MISO  13
#define TFT_SCLK  12

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void drawHeader() {
  tft.fillScreen(ILI9341_BLACK);

  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_YELLOW);
  tft.setTextSize(2);
  tft.println("WiFi Scanner");
  tft.println("----------------");
}

void scanNetworks() {

  drawHeader();

  tft.setTextColor(ILI9341_WHITE);
  tft.println("Scanning...");

  Serial.println("Scanning WiFi...");

  int n = WiFi.scanNetworks();

  tft.fillScreen(ILI9341_BLACK);

  tft.setCursor(0, 0);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_CYAN);

  tft.printf("Found %d networks\n\n", n);

  Serial.printf("Found %d networks\n", n);

  if (n == 0) {
    tft.println("No networks found");
    return;
  }

  for (int i = 0; i < n; i++) {

    String ssid = WiFi.SSID(i);
    int rssi = WiFi.RSSI(i);

    tft.setTextColor(ILI9341_WHITE);

    tft.print(i + 1);
    tft.print(": ");

    if (ssid.length() > 15)
      ssid = ssid.substring(0, 15);

    tft.print(ssid);

    tft.print(" ");

    if (rssi > -60)
      tft.setTextColor(ILI9341_GREEN);
    else if (rssi > -80)
      tft.setTextColor(ILI9341_YELLOW);
    else
      tft.setTextColor(ILI9341_RED);

    tft.print(rssi);
    tft.println("dBm");

    Serial.printf(
      "%d | %s | %d dBm\n",
      i + 1,
      WiFi.SSID(i).c_str(),
      rssi
    );
  }

  WiFi.scanDelete();
}

void setup() {

  Serial.begin(115200);

  SPI.begin(TFT_SCLK, TFT_MISO, TFT_MOSI);

  tft.begin();
  tft.setRotation(1);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  delay(100);

  scanNetworks();
}

void loop() {

  static unsigned long lastScan = 0;

  if (millis() - lastScan > 10000) {

    lastScan = millis();

    scanNetworks();
  }
}