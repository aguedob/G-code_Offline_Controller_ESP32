#include "screen_manager.h"
#include "layout.h"

ScreenManager::ScreenManager(
    const Rect &navigationBounds,
    const NavigationItem *items,
    uint8_t itemCount,
    const Rect &headerBounds)
    : navigation(navigationBounds, items, itemCount),
      header(headerBounds)
{
    navigation.setOnSelect([this](uint8_t id)
                        { setActiveScreen(id); });
}

void ScreenManager::registerScreen(uint8_t id, IScreen *screen, const String &title)
{
    if (id >= MAX_SCREENS)
        return;

    screens[id].screen = screen;
    screens[id].title = title;
}

void ScreenManager::setActiveScreen(uint8_t id)
{
    if (id >= MAX_SCREENS || screens[id].screen == nullptr || id == currentId)
        return;

    if (screens[currentId].screen)
        screens[currentId].screen->onExit();

    currentId = id;

    if (display)
    {
        display->fillRect(
            Layout::Content.x, Layout::Content.y,
            Layout::Content.width, Layout::Content.height,
            Theme::Background);
    }

    header.setTitle(currentId == 0 ? String("CNC CONTROL") : screens[currentId].title);
    screens[currentId].screen->onEnter();
}

void ScreenManager::draw(DisplayManager &displayRef)
{
    display = &displayRef;

    header.draw(displayRef);
    navigation.draw(displayRef);

    if (screens[currentId].screen)
        screens[currentId].screen->draw(displayRef);
}

void ScreenManager::update()
{
    if (screens[currentId].screen)
        screens[currentId].screen->update();
}

bool ScreenManager::handleTouch(const TouchEvent &event)
{
    if (header.handleTouch(event))
        return true;
        
    if (navigation.handleTouch(event))
        return true;

    if (screens[currentId].screen)
        return screens[currentId].screen->handleTouch(event);

    return false;
}

void ScreenManager::setSdStatus(bool ready)
{
    header.setSdStatus(ready);
}

void ScreenManager::setWifiStatus(bool connected)
{
    header.setWifiStatus(connected);
}

void ScreenManager::setMachineStatus(bool connected, GrblState state)
{ 
    header.setMachineStatus(connected, state);
}
void ScreenManager::showInitialScreen(uint8_t id)
{
    if (id >= MAX_SCREENS || screens[id].screen == nullptr)
        return;

    currentId = id;
    header.setTitle(screens[id].title);
    screens[id].screen->onEnter();
}

void ScreenManager::switchToScreen(uint8_t id)
{
    navigation.setSelectedIndex(id);
    setActiveScreen(id);
}

void ScreenManager::invalidateAll()
{
    navigation.invalidate();
    header.invalidate();

    if (screens[currentId].screen)
        screens[currentId].screen->invalidateAll();
}

void ScreenManager::redrawAll()
{
    if (display)
    {

        display->fillRect(0, 0, display->width(), display->height(), Theme::Background);
    }

    invalidateAll();
}
