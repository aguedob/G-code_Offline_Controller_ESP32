#include "button_widget.h"
#include "../../lucide_icons.h"

ButtonWidget::ButtonWidget(const Rect& bounds, const String& text) : Widget(bounds), text(text)
{}

bool ButtonWidget::contains(
    uint16_t x,
    uint16_t y) const
{
    return bounds.contains(x,y);
}

void ButtonWidget::setSelected(bool value)
{
    if(selected == value)
        return;

    selected = value;

    invalidate();
}

bool ButtonWidget::isSelected() const
{
    return selected;
}

void ButtonWidget::setEnabled(bool value)
{
    if (enabled == value)
        return;
    enabled = value;
    pressed = false;
    trackingPress = false;
    invalidate();
}

void ButtonWidget::setAccent(uint16_t color)
{
    if (accent == color)
        return;
    accent = color;
    invalidate();
}

void ButtonWidget::setIcon(const uint8_t* bitmap)
{
    if (icon == bitmap)
        return;
    icon = bitmap;
    invalidate();
}

void ButtonWidget::setText(const String& value)
{
    if(text == value)
        return;

    text = value;

    invalidate();
}


void ButtonWidget::draw(DisplayManager& display)
{
    if (!dirty)
        return;

    const uint16_t color = !enabled ? Theme::Panel : pressed ? Theme::Border
                                   : selected ? Theme::ButtonPlayBackground : accent;
    display.fillRoundRect(bounds.x, bounds.y, bounds.width, bounds.height, 4, color);

    const bool showIcon = icon && bounds.width >= 76;
    const int16_t iconSpace = showIcon ? Lucide::Size + 4 : 0;
    const int16_t textSpace = bounds.width - 8 - iconSpace;
    const uint8_t font = display.getTextWidth(text, 2) <= textSpace ? 2 : 1;
    String caption = text;
    if (display.getTextWidth(caption, font) > textSpace)
    {
        while (caption.length() && display.getTextWidth(caption + "...", font) > textSpace)
            caption.remove(caption.length() - 1);
        caption += "...";
    }

    const int16_t x = bounds.x + (bounds.width - display.getTextWidth(caption, font) - iconSpace) / 2;
    const int16_t textY = bounds.y + bounds.height / 2 - 4 * font;
    const uint16_t foreground = enabled ? Theme::Text : Theme::TextSecondary;
    if (showIcon)
        display.drawBitmap(x, bounds.y + (bounds.height - Lucide::Size) / 2,
                           icon, Lucide::Size, Lucide::Size, foreground);
    display.drawText(caption, x + iconSpace, textY, foreground, font);

    dirty = false;
}

bool ButtonWidget::handleTouch(const TouchEvent& event)
{
    if (!enabled)
        return false;

    if (event.type == TouchType::Pressed)
    {
        if (!contains(event.point.x, event.point.y))
            return false;

        pressed = true;
        trackingPress = true;
        invalidate();
        return true;
    }

    if (event.type == TouchType::Released && trackingPress)
    {
        pressed = false;
        trackingPress = false;
        invalidate();

        if (contains(event.point.x, event.point.y))
        {
            if (onPress)
                onPress();
        }

        return true;
    }

    return false;
}

void ButtonWidget::setOnPress(PressCallback callback)
{
    onPress = callback;
}

const String& ButtonWidget::getText() const { return text; }
