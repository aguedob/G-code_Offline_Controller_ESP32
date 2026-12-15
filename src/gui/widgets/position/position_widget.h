#pragma once

#include "../../core/widget.h"
#include "../../../machine/grbl_controller.h"

class PositionWidget : public Widget
{
public:
    PositionWidget(const Rect& bounds, bool horizontal);
    void setPositionStatus(const GrblStatus& status, bool connected);
    void draw(DisplayManager& display) override;

private:
    bool horizontal;
    bool valid = false;
    bool work = false;
    float values[3]{};
};
