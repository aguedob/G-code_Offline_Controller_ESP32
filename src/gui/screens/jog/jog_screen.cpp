#include "jog_screen.h"
#include "../../core/layout.h"
#include "../../lucide_icons.h"

JogScreen::JogScreen(GrblController& controller, AppSettingsManager& settings)
    : grbl(controller),
      appSettings(settings),
      position(Rect{8, 36, 304, 34}, true),
      step01Button(Rect{8, 74, 66, 35}, "0.1 mm"),
      step1Button(Rect{80, 74, 66, 35}, "1 mm"),
      step10Button(Rect{152, 74, 66, 35}, "10 mm"),
      setupButton(Rect{224, 74, 88, 35}, "Setup"),
      xPlusButton(Rect{8, 114, 96, 36}, "X+"),
      yPlusButton(Rect{112, 114, 96, 36}, "Y+"),
      zPlusButton(Rect{216, 114, 96, 36}, "Z+"),
      xMinusButton(Rect{8, 155, 96, 36}, "X-"),
      yMinusButton(Rect{112, 155, 96, 36}, "Y-"),
      zMinusButton(Rect{216, 155, 96, 36}, "Z-"),
      homeButton(Rect{8, 76, 96, 43}, "Home"),
      zeroXYButton(Rect{112, 76, 96, 43}, "Zero XY"),
      zeroZButton(Rect{216, 76, 96, 43}, "Zero Z"),
      probeButton(Rect{8, 125, 96, 43}, "Z Probe"),
      unlockButton(Rect{112, 125, 96, 43}, "Unlock"),
      backButton(Rect{216, 125, 96, 43}, "Back")
{
    step1Button.setSelected(true);
    step01Button.setOnPress([this]() { selectStep(0.1f, &step01Button); });
    step1Button.setOnPress([this]() { selectStep(1.0f, &step1Button); });
    step10Button.setOnPress([this]() { selectStep(10.0f, &step10Button); });
    setupButton.setOnPress([this]() { showSetup(true); });
    backButton.setOnPress([this]() { showSetup(false); });

    auto bindJog = [this](ButtonWidget& button, char axis, int direction) {
        button.setOnPress([this, axis, direction]() {
            if (canMove())
                grbl.jog(axis, direction * jogStep, appSettings.getJogFeedRate());
        });
    };
    bindJog(xPlusButton, 'X', 1);
    bindJog(xMinusButton, 'X', -1);
    bindJog(yPlusButton, 'Y', 1);
    bindJog(yMinusButton, 'Y', -1);
    bindJog(zPlusButton, 'Z', 1);
    bindJog(zMinusButton, 'Z', -1);

    homeButton.setIcon(Lucide::Home);
    zeroXYButton.setIcon(Lucide::Zero);
    zeroZButton.setIcon(Lucide::Zero);
    probeButton.setIcon(Lucide::Probe);
    unlockButton.setIcon(Lucide::Unlock);

    homeButton.setOnPress([this]() {
        if (isConnected() && !motionBusy &&
            (grbl.getStatus().state == GrblState::Idle || grbl.getStatus().state == GrblState::Alarm))
            grbl.home();
    });
    zeroXYButton.setOnPress([this]() {
        if (canMove())
            grbl.setWorkZeroXY();
    });
    zeroZButton.setOnPress([this]() {
        if (canMove())
            grbl.setWorkZeroAxis('Z');
    });
    probeButton.setOnPress([this]() {
        if (canMove())
            grbl.probeZ(15.0f, 100.0f);
    });
    unlockButton.setOnPress([this]() {
        if (isConnected() && !motionBusy && grbl.getStatus().state == GrblState::Alarm)
            grbl.sendLine("$X");
    });

    jogWidgets = {&position, &step01Button, &step1Button, &step10Button, &setupButton,
                  &xPlusButton, &yPlusButton, &zPlusButton, &xMinusButton, &yMinusButton, &zMinusButton};
    setupWidgets = {&position, &homeButton, &zeroXYButton, &zeroZButton, &probeButton, &unlockButton, &backButton};
    widgets = jogWidgets;
    update();
}

bool JogScreen::isConnected() const
{
    return grbl.getConnectionState() == GrblConnectionState::Connected;
}

bool JogScreen::canMove() const
{
    return isConnected() && !motionBusy && grbl.getStatus().state == GrblState::Idle;
}

void JogScreen::showSetup(bool show)
{
    widgets = show ? setupWidgets : jogWidgets;
    clearContent = true;
    invalidateAll();
}

void JogScreen::onExit()
{
    showSetup(false);
}

void JogScreen::draw(DisplayManager& display)
{
    if (clearContent)
    {
        display.fillRect(Layout::Content.x, Layout::Content.y, Layout::Content.width,
                         Layout::Content.height, Theme::Background);
        clearContent = false;
    }
    IScreen::draw(display);
}

void JogScreen::update()
{
    const auto& status = grbl.getStatus();
    const bool ready = canMove();
    const bool alarm = isConnected() && !motionBusy && status.state == GrblState::Alarm;

    position.setPositionStatus(status, isConnected());
    for (auto* control : {&xPlusButton, &xMinusButton, &yPlusButton, &yMinusButton,
                          &zPlusButton, &zMinusButton, &zeroXYButton, &zeroZButton})
        control->setEnabled(ready);
    probeButton.setEnabled(ready && grbl.canProbeZ());
    homeButton.setEnabled(ready || alarm);
    unlockButton.setEnabled(alarm);
}

void JogScreen::selectStep(float step, ButtonWidget* selectedButton)
{
    jogStep = step;
    step01Button.setSelected(selectedButton == &step01Button);
    step1Button.setSelected(selectedButton == &step1Button);
    step10Button.setSelected(selectedButton == &step10Button);
}
