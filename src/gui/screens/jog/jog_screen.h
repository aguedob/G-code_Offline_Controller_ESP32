#pragma once

#include "../../core/screen.h"
#include "../../widgets/button/button_widget.h"
#include "../../widgets/position/position_widget.h"
#include "../../../app/app_settings_manager.h"

class JogScreen : public IScreen
{
public:
    JogScreen(GrblController& grbl, AppSettingsManager& appSettings);

    void update() override;
    void draw(DisplayManager& display) override;
    void onExit() override;
    void setMotionBusy(bool busy) { motionBusy = busy; }

private:
    GrblController& grbl;
    AppSettingsManager& appSettings;
    PositionWidget position;

    ButtonWidget step01Button, step1Button, step10Button, setupButton;
    ButtonWidget xPlusButton, yPlusButton, zPlusButton;
    ButtonWidget xMinusButton, yMinusButton, zMinusButton;

    ButtonWidget homeButton, zeroXYButton, zeroZButton;
    ButtonWidget probeButton, unlockButton, backButton;

    std::vector<Widget*> jogWidgets;
    std::vector<Widget*> setupWidgets;
    bool clearContent = false;
    bool motionBusy = false;
    float jogStep = 1.0f;

    bool isConnected() const;
    bool canMove() const;
    void showSetup(bool show);
    void selectStep(float step, ButtonWidget* selectedButton);
};
