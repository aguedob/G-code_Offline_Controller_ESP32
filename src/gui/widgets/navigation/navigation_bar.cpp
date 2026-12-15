#include "navigation_bar.h"
#include "../../lucide_icons.h"
NavigationBar::NavigationBar(const Rect& bounds, const NavigationItem* items, uint8_t count)
    : Widget(bounds), items(items), count(count)
{}

int16_t NavigationBar::itemWidth() const
{
    return bounds.width / count;
}

void NavigationBar::setOnSelect(SelectCallback callback)
{
    onSelect = callback;
}

void NavigationBar::setSelectedIndex(uint8_t index)
{
    if (index >= count || index == selectedIndex)
        return;

    selectedIndex = index;
    invalidate();
}

uint8_t NavigationBar::getSelectedIndex() const
{
    return selectedIndex;
}

bool NavigationBar::handleTouch(const TouchEvent& event)
{
    if (event.type != TouchType::Pressed)
        return false;

    if (!bounds.contains(event.point.x, event.point.y))
        return false;

    uint8_t index = (event.point.x - bounds.x) / itemWidth();

    if (index >= count)
        return false;

    if (index != selectedIndex)
    {
        selectedIndex = index;
        invalidate();

        if (onSelect)
            onSelect(selectedIndex);
    }

    return true; // The sidebar always "consumes" the touch within its bounds
}

void NavigationBar::draw(DisplayManager& display)
{
    if (!dirty)
        return;

    const int16_t width = itemWidth();
    for (uint8_t i = 0; i < count; i++)
    {
        const int16_t x = bounds.x + i * width;
        const bool selected = i == selectedIndex;
        const uint16_t color = selected ? Theme::Success : Theme::TextSecondary;
        display.fillRect(x, bounds.y, width, bounds.height, selected ? Theme::SidebarSelected : Theme::Panel);
        if (selected)
            display.fillRect(x, bounds.y, width, 2, Theme::Success);

        drawIcon(display, items[i].icon, x + width / 2, bounds.y + 16, color);
        String label = items[i].label;
        if (display.getTextWidth(label, 1) > width - 6)
        {
            while (label.length() && display.getTextWidth(label + "...", 1) > width - 6)
                label.remove(label.length() - 1);
            label += "...";
        }
        display.drawText(label, x + (width - display.getTextWidth(label, 1)) / 2,
                         bounds.y + 30, color, 1);
    }

    dirty = false;
}

void NavigationBar::drawIcon(DisplayManager& display, IconId icon, int16_t cx, int16_t cy, uint16_t color) const
{
    const unsigned char* bitmap = nullptr;

    switch (icon)
    {
        case IconId::Home:     bitmap = Lucide::Home;     break;
        case IconId::Files:    bitmap = Lucide::Files;    break;
        case IconId::Prepare:  bitmap = Lucide::Jog;  break;
        case IconId::Tools:    bitmap = Lucide::Tools;    break;
        case IconId::Settings: bitmap = Lucide::Settings; break;
    }

    if (!bitmap)
        return;

    display.drawBitmap(
        cx - Lucide::Size / 2,
        cy - Lucide::Size / 2,
        bitmap,
        Lucide::Size,
        Lucide::Size,
        color);
}