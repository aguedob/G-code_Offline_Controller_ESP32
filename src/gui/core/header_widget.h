#pragma once

#include "../widgets/label/label_widget.h"
#include "../widgets/icon/icon_widget.h"
#include "../widgets/icon_button/icon_button_widget.h"
#include "../../machine/grbl_controller.h"
#include "../theme.h"
#include <functional>
class HeaderWidget
{
public:
    HeaderWidget(const Rect &bounds);

    void draw(DisplayManager &display);

    void setTitle(const String &title);
    void setSdStatus(bool ready);
    void setWifiStatus(bool connected);
    void setMachineStatus(bool connected, GrblState state);
    void invalidate()
    {
        titleLabel.invalidate();
        sdIcon.invalidate();
        wifiIcon.invalidate();
        machineLabel.invalidate();
        dirty = true;
        consoleButton.invalidate();
    }

    void setOnConsolePress(std::function<void()> callback);
    bool handleTouch(const TouchEvent& event);
private:
    Rect bounds;
    bool dirty = true;
    LabelWidget titleLabel;
    LabelWidget machineLabel;
    IconWidget sdIcon;
    IconWidget wifiIcon;
    IconButtonWidget consoleButton;
};