#include "position_widget.h"
#include "position_digits.h"
#include "../../theme.h"

PositionWidget::PositionWidget(const Rect& bounds, bool horizontal)
    : Widget(bounds), horizontal(horizontal)
{}

void PositionWidget::setPositionStatus(const GrblStatus& status, bool connected)
{
    const bool ready = connected && status.positionValid &&
                       isfinite(status.x) && isfinite(status.y) && isfinite(status.z);
    const bool workPosition = ready && status.workPosition;
    if (valid == ready && work == workPosition &&
        (!ready || (values[0] == status.x && values[1] == status.y && values[2] == status.z)))
        return;

    valid = ready;
    work = workPosition;
    values[0] = status.x;
    values[1] = status.y;
    values[2] = status.z;
    invalidate();
}

void PositionWidget::draw(DisplayManager& display)
{
    if (!dirty)
        return;

    display.fillRoundRect(bounds.x, bounds.y, bounds.width, bounds.height, 4, Theme::Panel);
    display.drawText(valid && !work ? "MACHINE POSITION" : "WORK POSITION",
                     bounds.x + 7, bounds.y + 4, Theme::TextSecondary, 1);

    constexpr const char* labels[] = {"X", "Y", "Z"};
    constexpr uint16_t colors[] = {Theme::AxisX, Theme::AxisY, Theme::AxisZ};
    const int16_t columnWidth = horizontal ? bounds.width / 3 : bounds.width;
    const int16_t maxDigits = (columnWidth - 24) / PositionDigits::Width;

    for (uint8_t i = 0; i < 3; i++)
    {
        const int16_t x = bounds.x + (horizontal ? i * columnWidth : 0);
        const int16_t y = bounds.y + 13 + (horizontal ? 0 : i * 22);
        display.drawText(labels[i], x + 7, y + 3, colors[i], 2);

        String number = valid ? String(values[i], 3) : String("--");
        for (int decimals = 2; valid && number.length() > maxDigits && decimals >= 0; decimals--)
            number = String(values[i], decimals);
        if (number.length() > maxDigits)
            number = "--";
        int16_t glyphX = x + columnWidth - 6 - number.length() * PositionDigits::Width;
        for (unsigned j = 0; j < number.length(); j++)
        {
            const char* glyph = strchr(PositionDigits::Characters, number[j]);
            if (glyph && *glyph)
                display.drawBitmap(glyphX, y, PositionDigits::Glyphs[glyph - PositionDigits::Characters],
                                   PositionDigits::Width, PositionDigits::Height, Theme::Text);
            glyphX += PositionDigits::Width;
        }
    }

    dirty = false;
}
