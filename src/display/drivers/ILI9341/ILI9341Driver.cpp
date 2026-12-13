#include "ILI9341Driver.h"
#include <pins.h>
#include <driver/ledc.h>
static constexpr uint32_t BACKLIGHT_LEDC_FREQ = 5000;
static constexpr uint8_t BACKLIGHT_LEDC_RESOLUTION = 8; // 0-255

ILI9341Driver::ILI9341Driver(){}

bool ILI9341Driver::begin()
{
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
#ifndef E32R28T
    invertDisplay(true);
#else
    pinMode(TOUCH_CS_PIN, OUTPUT);
    pinMode(TOUCH_CLK_PIN, OUTPUT);
    pinMode(TOUCH_MOSI_PIN, OUTPUT);
    pinMode(TOUCH_MISO_PIN, INPUT);
    pinMode(TOUCH_IRQ_PIN, INPUT);
    digitalWrite(TOUCH_CS_PIN, HIGH);
    digitalWrite(TOUCH_CLK_PIN, LOW);
#endif
    if (TFT_BACKLIGHT_PIN >= 0)
    {
        ledcAttach(TFT_BACKLIGHT_PIN, BACKLIGHT_LEDC_FREQ, BACKLIGHT_LEDC_RESOLUTION);
#ifdef E32R28T
        ledcWrite(TFT_BACKLIGHT_PIN, 255); // Calibration runs before the splash fade.
#else
        ledcWrite(TFT_BACKLIGHT_PIN, 0);
#endif
    }
    return true;
}

void ILI9341Driver::clear(uint16_t color)
{
    tft.fillScreen(color);
}

void ILI9341Driver::setRotation(uint8_t rotation)
{
    tft.setRotation(rotation);
}

void ILI9341Driver::invertDisplay(bool invert)
{
    tft.invertDisplay(invert);
}

uint16_t ILI9341Driver::width() const
{
    return const_cast<ILI9341Driver *>(this)->tft.width();
}

uint16_t ILI9341Driver::height() const
{
    return const_cast<ILI9341Driver *>(this)->tft.height();
}

bool ILI9341Driver::calibrateTouch(uint16_t calData[5])
{
#ifdef E32R28T
    // Four corners determine swapped axes and direction without assuming panel orientation.
    const int16_t px[4] = {20, 299, 20, 299};
    const int16_t py[4] = {20, 20, 219, 219};
    uint16_t rx[4], ry[4];
    tft.fillScreen(TFT_BLACK);
    tft.drawString("Touch each cross", 60, 100, 2);
    for (int i = 0; i < 4; ++i) {
        tft.drawLine(px[i]-8, py[i], px[i]+8, py[i], TFT_MAGENTA);
        tft.drawLine(px[i], py[i]-8, px[i], py[i]+8, TFT_MAGENTA);
        while (digitalRead(TOUCH_IRQ_PIN) == LOW) delay(10);
        while (!touchReadRaw(rx[i], ry[i])) delay(10);
        delay(150);
        while (digitalRead(TOUCH_IRQ_PIN) == LOW) delay(10);
        tft.drawLine(px[i]-8, py[i], px[i]+8, py[i], TFT_BLACK);
        tft.drawLine(px[i], py[i]-8, px[i], py[i]+8, TFT_BLACK);
    }
    bool swap = abs((int)ry[1] - (int)ry[0]) > abs((int)rx[1] - (int)rx[0]);
    uint16_t *horizontal = swap ? ry : rx;
    uint16_t *vertical = swap ? rx : ry;
    int x0 = (horizontal[0] + horizontal[2]) / 2;
    int x1 = (horizontal[1] + horizontal[3]) / 2;
    int y0 = (vertical[0] + vertical[1]) / 2;
    int y1 = (vertical[2] + vertical[3]) / 2;
    if (abs(x1-x0) < 200 || abs(y1-y0) < 200) return false;
    calData[0]=x0; calData[1]=x1; calData[2]=y0; calData[3]=y1; calData[4]=swap;
    setTouchCalibration(calData);
#else
    tft.calibrateTouch(
        calData,
        TFT_MAGENTA,
        TFT_BLACK,
        15);
#endif

    return true;
}

void ILI9341Driver::setTouchCalibration(
    uint16_t calData[5])
{
#ifdef E32R28T
    memcpy(touchCalibration, calData, sizeof(touchCalibration));
#else
    tft.setTouch(calData);
#endif
}

void ILI9341Driver::drawText(
    const String &text,
    int16_t x,
    int16_t y,
    uint16_t color,
    uint8_t font)
{
    tft.setTextColor(color);

    tft.setTextFont(font);

    tft.drawString(text, x, y);
}

void ILI9341Driver::drawPixel(
    int16_t x,
    int16_t y,
    uint16_t color)
{
    tft.drawPixel(x, y, color);
}

void ILI9341Driver::drawLine(
    int16_t x0,
    int16_t y0,
    int16_t x1,
    int16_t y1,
    uint16_t color)
{
    tft.drawLine(x0, y0, x1, y1, color);
}

void ILI9341Driver::drawRect(
    int16_t x,
    int16_t y,
    int16_t w,
    int16_t h,
    uint16_t color)
{
    tft.drawRect(x, y, w, h, color);
}

void ILI9341Driver::fillRect(
    int16_t x,
    int16_t y,
    int16_t w,
    int16_t h,
    uint16_t color)
{
    tft.fillRect(x, y, w, h, color);
}

void ILI9341Driver::drawCircle(
    int16_t x,
    int16_t y,
    int16_t r,
    uint16_t color)
{
    tft.drawCircle(x, y, r, color);
}

void ILI9341Driver::fillCircle(
    int16_t x,
    int16_t y,
    int16_t r,
    uint16_t color)
{
    tft.fillCircle(x, y, r, color);
}

bool ILI9341Driver::getTouch(
    uint16_t &x,
    uint16_t &y)
{
#ifdef E32R28T
    uint16_t rawX, rawY;
    if (!touchReadRaw(rawX, rawY)) return false;
    int hx = touchCalibration[4] ? rawY : rawX;
    int vy = touchCalibration[4] ? rawX : rawY;
    if (touchCalibration[0] == touchCalibration[1] || touchCalibration[2] == touchCalibration[3]) return false;
    x = constrain(map(hx, touchCalibration[0], touchCalibration[1], 20, 299), 0, 319);
    y = constrain(map(vy, touchCalibration[2], touchCalibration[3], 20, 219), 0, 239);
    return true;
#else
    return tft.getTouch(&x, &y);
#endif
}

void ILI9341Driver::drawBitmap(
    int16_t x,
    int16_t y,
    const uint8_t *bitmap,
    int16_t w,
    int16_t h,
    uint16_t color)
{
    tft.drawBitmap(x, y, bitmap, w, h, color);
}

void ILI9341Driver::fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t radius, uint16_t color)
{
    tft.fillRoundRect(x, y, w, h, radius, color);
}


void ILI9341Driver::setClipRect(int16_t x, int16_t y, int16_t w, int16_t h)
{
    tft.setViewport(x, y, w, h, false);
}

void ILI9341Driver::clearClipRect()
{
    tft.resetViewport();
}

int16_t ILI9341Driver::getTextWidth(const String& text, uint8_t font)
{
    return tft.textWidth(text, font);
}

void ILI9341Driver::setBacklightLevel(uint8_t percent)
{
    if (TFT_BACKLIGHT_PIN < 0)
        return;

    percent = constrain(percent, (uint8_t)0, (uint8_t)100);
    uint8_t dutyValue = map(percent, 0, 100, 0, 255);

    ledcWrite(TFT_BACKLIGHT_PIN, dutyValue);
}

bool ILI9341Driver::hasBacklightControl() const
{
    return TFT_BACKLIGHT_PIN >= 0;
}

void ILI9341Driver::sleepPanel()
{
    if (panelAsleep) return;

    tft.writecommand(0x28);   // Display OFF
    delay(10);
    tft.writecommand(0x10);   // Sleep IN
    delay(5);                

    panelSleptAt = millis();
    panelAsleep = true;
}

void ILI9341Driver::wakePanel()
{
    if (!panelAsleep) return;

    // There must be an interval of >= 120 ms between Sleep IN and Sleep OUT.
    unsigned long since = millis() - panelSleptAt;
    if (since < 120) delay(120 - since);

    tft.writecommand(0x11);   // Sleep OUT
    delay(120);
    tft.writecommand(0x29);   // Display ON

    panelAsleep = false;
}
#ifdef E32R28T
uint16_t ILI9341Driver::touchReadChannel(uint8_t command)
{
    digitalWrite(TOUCH_CS_PIN, LOW);
    for (int bit = 7; bit >= 0; --bit) {
        digitalWrite(TOUCH_MOSI_PIN, (command >> bit) & 1);
        digitalWrite(TOUCH_CLK_PIN, HIGH);
        delayMicroseconds(2);
        digitalWrite(TOUCH_CLK_PIN, LOW);
        delayMicroseconds(2);
    }
    uint16_t value = 0;
    for (int bit = 0; bit < 16; ++bit) {
        digitalWrite(TOUCH_CLK_PIN, HIGH);
        delayMicroseconds(2);
        value = (value << 1) | digitalRead(TOUCH_MISO_PIN);
        digitalWrite(TOUCH_CLK_PIN, LOW);
        delayMicroseconds(2);
    }
    digitalWrite(TOUCH_CS_PIN, HIGH);
    return (value >> 3) & 0x0fff;
}

bool ILI9341Driver::touchReadRaw(uint16_t &x, uint16_t &y)
{
    if (digitalRead(TOUCH_IRQ_PIN) != LOW) return false;
    uint32_t sx = 0, sy = 0;
    for (int i = 0; i < 4; ++i) {
        sx += touchReadChannel(0xD0);
        sy += touchReadChannel(0x90);
    }
    if (digitalRead(TOUCH_IRQ_PIN) != LOW) return false;
    x = sx / 4; y = sy / 4;
    return true;
}
#endif
