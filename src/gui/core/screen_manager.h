#pragma once

#include "../widgets/navigation/navigation_bar.h"
#include "header_widget.h"
#include "screen.h"

class ScreenManager
{
public:
    static constexpr uint8_t MAX_SCREENS = 8;

    ScreenManager(
        const Rect& navigationBounds,
        const NavigationItem* items,
        uint8_t itemCount,
        const Rect& headerBounds);

    void registerScreen(uint8_t id, IScreen* screen, const String& title);

    void draw(DisplayManager& display);
    void update();
    bool handleTouch(const TouchEvent& event);
    

    void setSdStatus(bool ready);
    void setWifiStatus(bool connected);
    void setMachineStatus(bool connected, GrblState state);
    void showInitialScreen(uint8_t id);
    void switchToScreen(uint8_t id);

    void invalidateAll();
    void redrawAll();

    void setOnConsolePress(std::function<void()> callback) { header.setOnConsolePress(callback); }
private:
    struct ScreenEntry
    {
        IScreen* screen = nullptr;
        String title;
    };

    NavigationBar navigation;
    HeaderWidget header;

    ScreenEntry screens[MAX_SCREENS];
    uint8_t currentId = 0;

    DisplayManager* display = nullptr;

    void setActiveScreen(uint8_t id);
};