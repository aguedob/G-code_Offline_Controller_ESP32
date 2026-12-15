#include "menu_row_widget.h"

MenuRowWidget::MenuRowWidget(const Rect& bounds, const String& label)
    : Widget(bounds), label(label)
{}

void MenuRowWidget::setOnPress(PressCallback callback) { onPress = callback; }

bool MenuRowWidget::handleTouch(const TouchEvent& event)
{
    if (event.type == TouchType::Pressed)
    {
        if (!bounds.contains(event.point.x, event.point.y))
            return false;

        pressed = true;
        invalidate();
        return true;
    }

    if (event.type == TouchType::Released && pressed)
    {
        pressed = false;
        invalidate();

        if (bounds.contains(event.point.x, event.point.y) && onPress)
            onPress();

        return true;
    }

    return false;
}

void MenuRowWidget::draw(DisplayManager& display)
{
    if (!dirty) return;

    uint16_t bg = pressed ? Theme::SidebarSelected : Theme::Panel;
    display.fillRoundRect(bounds.x, bounds.y, bounds.width, bounds.height, 4, bg);

    const int16_t centerY = bounds.y + bounds.height / 2;
    const int16_t valueWidth = min((int16_t)88, display.getTextWidth(value, 2));
    const int16_t labelWidth = bounds.width - (value.length() ? valueWidth + 30 : 36);
    const uint8_t labelFont = display.getTextWidth(label, 2) <= labelWidth ? 2 : 1;
    auto fit = [&](String text, int16_t width, uint8_t font) -> String {
        if (display.getTextWidth(text, font) <= width)
            return text;
        while (text.length() && display.getTextWidth(text + "...", font) > width)
            text.remove(text.length() - 1);
        return text + "...";
    };
    display.drawText(fit(label, labelWidth, labelFont), bounds.x + 12,
                     centerY - 4 * labelFont, Theme::Text, labelFont);

    if (value.length() > 0)
    {
        const uint8_t font = display.getTextWidth(value, 2) <= valueWidth ? 2 : 1;
        String caption = fit(value, valueWidth, font);
        int16_t x = bounds.x + bounds.width - 12 - display.getTextWidth(caption, font);
        display.drawText(caption, x, centerY - 4 * font, Theme::Progress, font);
    }
    else
    {
        int16_t cx = bounds.x + bounds.width - 16;
        int16_t cy = bounds.y + bounds.height / 2;
        display.drawLine(cx, cy - 5, cx + 5, cy, Theme::TextSecondary);
        display.drawLine(cx + 5, cy, cx, cy + 5, Theme::TextSecondary);
    }

    dirty = false;
}

void MenuRowWidget::setValue(const String& newValue)
{
    if (value == newValue) return;
    value = newValue;
    invalidate();
}
