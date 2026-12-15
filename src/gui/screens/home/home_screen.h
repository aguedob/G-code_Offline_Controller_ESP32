#pragma once
#include <functional>
#include "../../../gcode/gcode_job_runner.h"
#include "../../../gcode/gcode_file_analyzer.h"
#include "../../core/screen.h"
#include "../../widgets/button/button_widget.h"
#include "../../widgets/gcode_preview/gcode_preview_widget.h"
#include "../../widgets/label/label_widget.h"
#include "../../widgets/panel/panel_widget.h"
#include "../../widgets/position/position_widget.h"
#include "../../widgets/progress_bar/progress_bar_widget.h"

class HomeScreen : public IScreen
{
public:
    HomeScreen(GrblController& grblController);
    void loadJob(IStorageDriver& driver, const String& path, bool previewEnabled, bool framingEnabled);
    using ActionCallback = std::function<void()>;

    void setOnPlayPause(ActionCallback callback);
    void setOnFraming(ActionCallback callback);
    void setOnStop(ActionCallback callback);

    float getProjectMinX() const;
    float getProjectMinY() const;
    float getProjectMaxX() const;
    float getProjectMaxY() const;
    String getFilename() const;

    uint32_t getTotalLines() const;
    bool hasValidProjectBounds() const;

    void updateMachineState(JobState jobState, const GrblStatus& status, uint32_t currentLine,
                            uint32_t totalLinesParam, unsigned long elapsedSeconds,
                            size_t filePosition, size_t fileSize, bool framing);
    void draw(DisplayManager& display) override;
    void onExit() override;

    const GCodePoint* getPreviewPoints() const { return gcodePreview.getPoints(); }
    uint16_t getPreviewPointCount() const { return gcodePreview.getPointCount(); }
private:
    GrblController& grbl;
    PanelWidget jobPanel;
    LabelWidget jobCaption;
    LabelWidget jobFilename;
    GCodePreviewWidget gcodePreview;
    ProgressBarWidget jobProgress;
    LabelWidget jobProgressPercentage;
    LabelWidget elapsedTimeLabel;

    PositionWidget position;
    ButtonWidget overridesButton;
    ButtonWidget playPauseButton;
    ButtonWidget stopButton;
    ButtonWidget framingButton;

    ButtonWidget backButton;
    LabelWidget feedLabel;
    ButtonWidget feedDown, feedReset, feedUp;
    LabelWidget spindleLabel;
    ButtonWidget spindleDown, spindleReset, spindleUp;

    std::vector<Widget*> jobWidgets;
    std::vector<Widget*> overrideWidgets;
    bool clearContent = false;

    void showOverrides(bool show);

    uint32_t totalLines = 0;
    uint32_t currentLine = 0;
    bool projectBoundsValid = false;

    ActionCallback onPlayPause; 
    ActionCallback onStop;
    ActionCallback onFraming;

    float projectMinX = 0, projectMinY = 0, projectMaxX = 0, projectMaxY = 0;
};