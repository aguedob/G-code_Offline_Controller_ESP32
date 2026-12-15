#include "numeric_pad_modal_widget.h"
#include "../../../i18n/translations.h"
NumericPadModalWidget::NumericPadModalWidget(const Rect& screenBounds)
    : screenBounds(screenBounds),
      panel(Rect{screenBounds.x, screenBounds.y, screenBounds.width, screenBounds.height}, Theme::Panel, 0),
      
      // Title and Input aligned proportionally above
      titleLabel(Rect{(int16_t)(screenBounds.x + 8), (int16_t)(screenBounds.y + 4), (int16_t)(screenBounds.width - 16), 16}, "", Theme::TextSecondary, 1, Theme::Panel, false),
      inputLabel(Rect{(int16_t)(screenBounds.x + 8), (int16_t)(screenBounds.y + 19), (int16_t)(screenBounds.width - 16), 23}, "", Theme::Text, 2, Theme::Panel, false),
      
      // Temporary initializations (dynamically recalculated in the constructor body)
      dotButton(Rect{0, 0, 0, 0}, "."),
      signButton(Rect{0, 0, 0, 0}, "+/-"),
      backspaceButton(Rect{0, 0, 0, 0}, "<-"),
      cancelButton(Rect{0, 0, 0, 0}, tr(StringId::Modal_Cancel)),
      submitButton(Rect{0, 0, 0, 0}, tr(StringId::Modal_Ok))
{
    constexpr int16_t padding = 8;
    constexpr int16_t gap = 4;
    constexpr int16_t keyHeight = 44;
    const int16_t keyWidth = (screenBounds.width - 2 * padding - 3 * gap) / 4;

    auto key = [&](int16_t column, int16_t row, int16_t width = 1) -> Rect {
        return {static_cast<int16_t>(screenBounds.x + padding + column * (keyWidth + gap)),
                static_cast<int16_t>(screenBounds.y + 46 + row * (keyHeight + gap)),
                static_cast<int16_t>(width * keyWidth + (width - 1) * gap), keyHeight};
    };

    for (uint8_t i = 0; i < 9; i++)
    {
        const uint8_t digit = i + 1;
        digitButtons[i] = ButtonWidget(key(i % 3, i / 3), String(digit));
        digitButtons[i].setOnPress([this, digit]() { appendChar('0' + digit); });
    }

    backspaceButton = ButtonWidget(key(3, 0), "<-");
    signButton = ButtonWidget(key(3, 1), "+/-");
    cancelButton = ButtonWidget(key(3, 2), tr(StringId::Modal_Cancel));
    dotButton = ButtonWidget(key(0, 3), ".");
    digitButtons[9] = ButtonWidget(key(1, 3), "0");
    submitButton = ButtonWidget(key(2, 3, 2), tr(StringId::Modal_Ok));
    submitButton.setSelected(true);

    digitButtons[9].setOnPress([this]() { appendChar('0'); });
    dotButton.setOnPress([this]() { appendChar('.'); });

    signButton.setOnPress([this]() {
        if (inputText.startsWith("-"))
            inputText.remove(0, 1);
        else
            inputText = "-" + inputText;
        inputLabel.setText(inputText);
    });

    backspaceButton.setOnPress([this]() {
        if (inputText.length() > 0)
        {
            inputText.remove(inputText.length() - 1);
            inputLabel.setText(inputText);
        }
    });

    cancelButton.setOnPress([this]() {
        hide();
        if (onCancel) onCancel();
    });

    submitButton.setOnPress([this]() {
        float result = inputText.toFloat();
        hide();
        if (onSubmit) onSubmit(result);
    });
}

void NumericPadModalWidget::setOnSubmit(SubmitCallback callback) { onSubmit = callback; }
void NumericPadModalWidget::setOnCancel(CancelCallback callback) { onCancel = callback; }

void NumericPadModalWidget::appendChar(char c)
{
    if (inputText.length() >= 12)
        return;

    if (c == '.' && inputText.indexOf('.') >= 0)
        return; 

    inputText += c;
    inputLabel.setText(inputText);
}

void NumericPadModalWidget::show(const String& title, float currentValue)
{
    titleLabel.setText(title);
    inputText = String(currentValue, 3);
    inputLabel.setText(inputText);

    visible = true;
    dirty = true;
}

void NumericPadModalWidget::hide() { visible = false; }
bool NumericPadModalWidget::isVisible() const { return visible; }

void NumericPadModalWidget::draw(DisplayManager& display)
{
    if (!visible)
        return;

    if (dirty)
    {
        display.fillRect(screenBounds.x, screenBounds.y, screenBounds.width, screenBounds.height, Theme::Background);
        dirty = false;

        panel.invalidate();
        titleLabel.invalidate();
        inputLabel.invalidate();
        for (uint8_t i = 0; i < 10; i++) digitButtons[i].invalidate();
        dotButton.invalidate();
        signButton.invalidate();
        backspaceButton.invalidate();
        cancelButton.invalidate();
        submitButton.invalidate();
    }

    panel.draw(display);
    titleLabel.draw(display);
    inputLabel.draw(display);

    for (uint8_t i = 0; i < 10; i++)
        digitButtons[i].draw(display);

    dotButton.draw(display);
    signButton.draw(display);
    backspaceButton.draw(display);
    cancelButton.draw(display);
    submitButton.draw(display);
}

bool NumericPadModalWidget::handleTouch(const TouchEvent& event)
{
    if (!visible)
        return false;

    for (uint8_t i = 0; i < 10; i++)
        digitButtons[i].handleTouch(event);

    dotButton.handleTouch(event);
    signButton.handleTouch(event);
    backspaceButton.handleTouch(event);
    cancelButton.handleTouch(event);
    submitButton.handleTouch(event);

    return true;
}