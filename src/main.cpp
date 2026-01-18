
#include <Arduino.h>

#define ENABLE_GxEPD2_GFX 1
#include <GxEPD2_3C.h>
#include <GxEPD2_BW.h>
#include <U8g2_for_Adafruit_GFX.h>a

namespace {

constexpr int8_t kEpdCsPin = 5;
constexpr int8_t kEpdDcPin = 19;
constexpr int8_t kEpdRstPin = 12;
constexpr int8_t kEpdBusyPin = 4;

GxEPD2_BW<GxEPD2_290_C90c, GxEPD2_290_C90c::HEIGHT> display(
    GxEPD2_290_C90c(kEpdCsPin, kEpdDcPin, kEpdRstPin, kEpdBusyPin));

U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;
uint32_t lastDisplayedMillis = 0;
constexpr uint32_t kUpdateIntervalMs = 250;

void drawStaticFrame();
void drawMillis(uint32_t value, bool partial);

}  // namespace

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000) {
    delay(10);
  }

  display.init(115200);
  display.setRotation(1);
  display.setTextColor(GxEPD_BLACK);

  u8g2Fonts.begin(display);  // connect u8g2 procedures to Adafruit GFX wrapper
  u8g2Fonts.setFont(u8g2_font_fub20_tr);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);

  drawStaticFrame();
  drawMillis(0, /*partial=*/false);
}

void loop() {
  if (millis() - lastDisplayedMillis < kUpdateIntervalMs) {
    return;
  }
  lastDisplayedMillis = millis();
  drawMillis(lastDisplayedMillis, /*partial=*/true);
}

namespace {

void drawStaticFrame() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    u8g2Fonts.setCursor(15, 40);
    u8g2Fonts.print("ESP32 millisecond counter");
  } while (display.nextPage());
}

void drawMillis(uint32_t value, bool partial) {
  char buffer[16];
  snprintf(buffer, sizeof(buffer), "%lu ms", static_cast<unsigned long>(value));

  u8g2Fonts.setFont(u8g2_font_fub20_tr);
  const uint16_t textWidth = static_cast<uint16_t>(u8g2Fonts.getUTF8Width(buffer));
  const int16_t ascent = u8g2Fonts.getFontAscent();
  const int16_t descent = u8g2Fonts.getFontDescent();
  const uint16_t textHeight = static_cast<uint16_t>(ascent - descent);

  const uint16_t originX = 20;
  const uint16_t originY = 120;

  if (partial) {
    constexpr uint16_t kPadding = 4;
    const uint16_t windowX = originX - kPadding;
    const uint16_t windowY = originY - textHeight - kPadding;
    const uint16_t windowW = textWidth + (kPadding * 2);
    const uint16_t windowH = textHeight + (kPadding * 2);
    display.setPartialWindow(windowX, windowY, windowW, windowH);
  } else {
    display.setFullWindow();
  }

  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    u8g2Fonts.setCursor(originX, originY);
    u8g2Fonts.print(buffer);
  } while (display.nextPage());
}

}  // namespace