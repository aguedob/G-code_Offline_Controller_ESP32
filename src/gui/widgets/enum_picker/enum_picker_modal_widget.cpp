#include "enum_picker_modal_widget.h"
#include "../../../i18n/translations.h"

EnumPickerModalWidget::EnumPickerModalWidget(const Rect& screenBounds)
    : screenBounds(screenBounds),
      panel(screenBounds, Theme::Background, 0),
      titleLabel(Rect{(int16_t)(screenBounds.x + 8), (int16_t)(screenBounds.y + 10), (int16_t)(screenBounds.width - 110), 34},
                 "", Theme::Text, 2, Theme::Background, true),
      cancelButton(Rect{(int16_t)(screenBounds.x + screenBounds.width - 96), (int16_t)(screenBounds.y + 6), 88, 44},
                   tr(StringId::Modal_Cancel)),
      options(Rect{(int16_t)(screenBounds.x + 8), (int16_t)(screenBounds.y + 50),
                   (int16_t)(screenBounds.width - 16), (int16_t)(screenBounds.height - 50)})
{
    cancelButton.setOnPress([this]() { hide(); });
}

void EnumPickerModalWidget::setOnSubmit(SubmitCallback callback) { onSubmit = callback; }

void EnumPickerModalWidget::show(const String& title, const char** labels, uint8_t count, uint8_t currentIndex)
{
    titleLabel.setText(title);

    optionCount = min(count, MAX_OPTIONS);

    const Rect listBounds = options.getBounds();
    options = ScrollPanelWidget(listBounds);

    for (uint8_t i = 0; i < optionCount; i++)
    {
        optionButtons[i] = ButtonWidget(
            Rect{0, 0, (int16_t)(listBounds.width - 7), 44},
            labels[i]);

        optionButtons[i].setSelected(i == currentIndex);

        uint8_t idx = i;
        optionButtons[i].setOnPress([this, idx]() {
            hide();
            if (onSubmit) onSubmit(idx);
        });
        options.addChild(&optionButtons[i], 0, i * 48);
    }

    visible = true;
    dirty = true;
}

void EnumPickerModalWidget::hide() { visible = false; }
bool EnumPickerModalWidget::isVisible() const { return visible; }

void EnumPickerModalWidget::draw(DisplayManager& display)
{
    if (!visible)
        return;

    if (dirty)
    {
        dirty = false;

        panel.invalidate();
        titleLabel.invalidate();
        cancelButton.invalidate();
        options.invalidate();
    }

    panel.draw(display);
    titleLabel.draw(display);

    cancelButton.draw(display);
    options.draw(display);
}

bool EnumPickerModalWidget::handleTouch(const TouchEvent& event)
{
    if (!visible)
        return false;

    if (!cancelButton.handleTouch(event))
        options.handleTouch(event);

    return true;
}
