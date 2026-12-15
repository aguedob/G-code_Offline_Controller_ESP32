#pragma once

#include <Arduino.h>
#include <functional>
#include "../../core/widget.h"
#include "../../theme.h"

class ButtonWidget : public Widget
{
public:
    ButtonWidget() = default;
    ButtonWidget(const Rect &bounds, const String &text);
    using PressCallback = std::function<void()>;

    void setOnPress(PressCallback callback);

    void draw(DisplayManager &display) override;

    bool handleTouch(const TouchEvent &event) override;

    bool contains(uint16_t x, uint16_t y) const;

    void setSelected(bool selected);

    bool isSelected() const;

    void setText(const String &text);
    void setEnabled(bool value);
    void setAccent(uint16_t color);
    void setIcon(const uint8_t* bitmap);

    const String &getText() const;

private:
    PressCallback onPress;
    String text;
    bool pressed = false;
    bool trackingPress = false;
    bool selected = false;
    bool enabled = true;
    uint16_t accent = Theme::Panel;
    const uint8_t* icon = nullptr;
};
