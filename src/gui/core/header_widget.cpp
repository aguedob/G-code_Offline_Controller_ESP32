#include "header_widget.h"
#include "../lucide_icons.h"

HeaderWidget::HeaderWidget(const Rect& bounds)
    : bounds(bounds),
      titleLabel(Rect{6, 4, 112, 24}, "CNC CONTROL", Theme::Text, 2, Theme::Panel, false),
      machineLabel(Rect{122, 4, 96, 24}, "Disconnected", Theme::Error, 2, Theme::Panel, false),
      sdIcon(Rect{222, 6, 20, 20}, Lucide::Storage, 20, 20, Theme::TextSecondary, Theme::Panel),
      wifiIcon(Rect{249, 6, 20, 20}, Lucide::Wifi, 20, 20, Theme::TextSecondary, Theme::Panel),
      consoleButton(Rect{275, 0, 45, 32}, Lucide::Console, 20, 20, Theme::Panel, Theme::Text, false)
{}

void HeaderWidget::setTitle(const String& title)
{
    titleLabel.setText(title);
}

void HeaderWidget::setSdStatus(bool ready)
{
    sdIcon.setColor(ready ? Theme::Success : Theme::TextSecondary);
}

void HeaderWidget::setWifiStatus(bool connected)
{
    wifiIcon.setColor(connected ? Theme::Success : Theme::TextSecondary);
}

void HeaderWidget::setMachineStatus(bool connected, GrblState state)
{
    const char* text = "Disconnected";
    uint16_t color = Theme::Error;
    if (connected)
    {
        switch (state)
        {
        case GrblState::Idle: text = "Idle"; color = Theme::Success; break;
        case GrblState::Run: text = "Run"; color = Theme::Success; break;
        case GrblState::Hold: text = "Hold"; color = Theme::Warning; break;
        case GrblState::Alarm: text = "Alarm"; break;
        case GrblState::Door: text = "Door"; color = Theme::Warning; break;
        case GrblState::Check: text = "Check"; color = Theme::Warning; break;
        case GrblState::Home: text = "Homing"; color = Theme::Warning; break;
        case GrblState::Jog: text = "Jog"; color = Theme::Success; break;
        case GrblState::Sleep: text = "Sleep"; color = Theme::Warning; break;
        default: text = "Connecting"; color = Theme::TextSecondary; break;
        }
    }
    machineLabel.setText(text);
    machineLabel.setColor(color);
}

void HeaderWidget::draw(DisplayManager& display)
{
    if (dirty)
    {
        display.fillRect(bounds.x, bounds.y, bounds.width, bounds.height, Theme::Panel);
        dirty = false;
    }
    titleLabel.draw(display);
    machineLabel.draw(display);
    sdIcon.draw(display);
    wifiIcon.draw(display);
    consoleButton.draw(display);
}

void HeaderWidget::setOnConsolePress(std::function<void()> callback)
{
    consoleButton.setOnPress(callback);
}

bool HeaderWidget::handleTouch(const TouchEvent& event)
{
    return consoleButton.handleTouch(event);
}
