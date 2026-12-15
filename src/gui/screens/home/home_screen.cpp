#include "home_screen.h"
#include "../../../i18n/translations.h"
#include "../../core/layout.h"
#include "../../lucide_icons.h"

HomeScreen::HomeScreen(GrblController& grblController)
    : grbl(grblController),
      jobPanel(Rect{8, 38, 172, 108}, Theme::Panel, 4),
      jobCaption(Rect{10, 40, 166, 12}, "CURRENT JOB", Theme::TextSecondary, 1, Theme::Panel),
      jobFilename(Rect{10, 52, 166, 18}, tr(StringId::Home_NoFile), Theme::Text, 2, Theme::Panel),
      gcodePreview(Rect{15, 72, 158, 47}, Theme::Background, Theme::Progress3, Theme::Text),
      jobProgress(Rect{15, 136, 158, 4}, Theme::JobPanel, Theme::Progress),
      jobProgressPercentage(Rect{132, 120, 41, 14}, "--", Theme::Text, 1, Theme::Panel, false),
      elapsedTimeLabel(Rect{10, 120, 115, 14}, "00:00:00", Theme::TextSecondary, 1, Theme::Panel, false),
      position(Rect{187, 38, 125, 80}, false),
      overridesButton(Rect{187, 120, 125, 28}, "Overrides"),
      playPauseButton(Rect{8, 152, 96, 38}, "Start"),
      stopButton(Rect{112, 152, 96, 38}, "Stop"),
      framingButton(Rect{216, 152, 96, 38}, "Frame"),
      backButton(Rect{216, 38, 96, 35}, "Back"),
      feedLabel(Rect{8, 76, 110, 30}, "Feed", Theme::Text, 2),
      feedDown(Rect{120, 77, 52, 35}, "-10%"),
      feedReset(Rect{178, 77, 76, 35}, "--"),
      feedUp(Rect{260, 77, 52, 35}, "+10%"),
      spindleLabel(Rect{8, 114, 110, 30}, "Spindle", Theme::Text, 2),
      spindleDown(Rect{120, 115, 52, 35}, "-10%"),
      spindleReset(Rect{178, 115, 76, 35}, "--"),
      spindleUp(Rect{260, 115, 52, 35}, "+10%")
{
    playPauseButton.setAccent(Theme::ButtonPlayBackground);
    playPauseButton.setIcon(Lucide::Start);
    stopButton.setAccent(Theme::ButtonStopBackground);
    stopButton.setIcon(Lucide::Stop);
    framingButton.setIcon(Lucide::Frame);
    overridesButton.setIcon(Lucide::Overrides);
    for (auto* control : {&playPauseButton, &stopButton, &framingButton, &overridesButton})
        control->setEnabled(false);

    playPauseButton.setOnPress([this]() { if (onPlayPause) onPlayPause(); });
    stopButton.setOnPress([this]() { if (onStop) onStop(); });
    framingButton.setOnPress([this]() { if (onFraming) onFraming(); });
    overridesButton.setOnPress([this]() { showOverrides(true); });
    backButton.setOnPress([this]() { showOverrides(false); });

    feedDown.setOnPress([this]() { grbl.adjustOverride(GrblOverride::Feed, -1); });
    feedReset.setOnPress([this]() { grbl.adjustOverride(GrblOverride::Feed, 0); });
    feedUp.setOnPress([this]() { grbl.adjustOverride(GrblOverride::Feed, 1); });
    spindleDown.setOnPress([this]() { grbl.adjustOverride(GrblOverride::Spindle, -1); });
    spindleReset.setOnPress([this]() { grbl.adjustOverride(GrblOverride::Spindle, 0); });
    spindleUp.setOnPress([this]() { grbl.adjustOverride(GrblOverride::Spindle, 1); });

    jobWidgets = {&jobPanel, &jobCaption, &jobFilename, &gcodePreview, &jobProgress,
                  &jobProgressPercentage, &elapsedTimeLabel, &position, &overridesButton,
                  &playPauseButton, &stopButton, &framingButton};
    overrideWidgets = {&backButton, &feedLabel, &feedDown, &feedReset, &feedUp,
                       &spindleLabel, &spindleDown, &spindleReset, &spindleUp, &playPauseButton, &stopButton};
    widgets = jobWidgets;
}

void HomeScreen::showOverrides(bool show)
{
    widgets = show ? overrideWidgets : jobWidgets;
    clearContent = true;
    invalidateAll();
}

void HomeScreen::onExit()
{
    showOverrides(false);
}

void HomeScreen::draw(DisplayManager& display)
{
    if (clearContent)
    {
        display.fillRect(Layout::Content.x, Layout::Content.y, Layout::Content.width,
                         Layout::Content.height, Theme::Background);
        clearContent = false;
    }
    IScreen::draw(display);
}

void HomeScreen::loadJob(IStorageDriver& driver, const String& path, bool previewEnabled, bool framingEnabled)
{
    int lastSlash = path.lastIndexOf('/');
    String filename = (lastSlash >= 0) ? path.substring(lastSlash + 1) : path;

    gcodePreview.clearPath();
    gcodePreview.setDisabledMessage(!previewEnabled);

    if (framingEnabled || previewEnabled)
    {
        GCodeFileInfo info = GCodeFileAnalyzer::analyze(driver, path, previewEnabled);

        if (!info.valid)
        {
            jobFilename.setText("Archivo invalido");
            projectBoundsValid = false;
            return;
        }

        jobFilename.setText(filename);
        totalLines = info.totalLines;
        currentLine = 0;

        projectMinX = info.minX;
        projectMinY = info.minY;
        projectMaxX = info.maxX;
        projectMaxY = info.maxY;
        projectBoundsValid = framingEnabled;

        if (previewEnabled)
        {
            gcodePreview.setProjectBounds(info.minX, info.minY, info.maxX, info.maxY);

            // The analyzer sampled these points while calculating the bounds,
            // avoiding a second complete read of the storage medium.
            for (uint16_t i = 0; i < info.previewPointCount; ++i)
                gcodePreview.addPoint(info.previewPoints[i].x, info.previewPoints[i].y);
        }
    }
    else
    {
        jobFilename.setText(filename);
        // With framing and preview disabled there is no need to inspect the
        // file before starting it.  Counting lines here required a complete
        // extra read and delayed opening on both SD and USB media.  A zero
        // total means that percentage progress is unavailable for this job.
        totalLines = 0;
        currentLine = 0;

        projectBoundsValid = false;
        gcodePreview.setDisabledMessage(true);
    }

    gcodePreview.setProgress(0);

    jobProgress.setValue(0);
    jobProgressPercentage.setText(totalLines ? "0%" : "--");
}
void HomeScreen::setOnPlayPause(ActionCallback callback) { onPlayPause = callback; }
void HomeScreen::setOnFraming(ActionCallback callback) { onFraming = callback; }
void HomeScreen::setOnStop(ActionCallback callback) { onStop = callback; }

float HomeScreen::getProjectMinX() const { return projectMinX; }
float HomeScreen::getProjectMinY() const { return projectMinY; }
float HomeScreen::getProjectMaxX() const { return projectMaxX; }
float HomeScreen::getProjectMaxY() const { return projectMaxY; }

String HomeScreen::getFilename() const { return jobFilename.getText(); }

uint32_t HomeScreen::getTotalLines() const { return totalLines; }

namespace
{
    String formatElapsed(unsigned long totalSeconds)
    {
        unsigned long h = totalSeconds / 3600;
        unsigned long m = (totalSeconds % 3600) / 60;
        unsigned long s = totalSeconds % 60;

        char buf[16];
        snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu", h, m, s);
        return String(buf);
    }
}

void HomeScreen::updateMachineState(JobState jobState, const GrblStatus& status, uint32_t line,
                                    uint32_t lines, unsigned long elapsedSeconds,
                                    size_t filePosition, size_t fileSize, bool framing)
{
    const bool connected = grbl.getConnectionState() == GrblConnectionState::Connected;
    const bool idle = connected && status.state == GrblState::Idle;
    const bool running = jobState == JobState::Running;
    const bool paused = jobState == JobState::Paused;
    const bool loaded = jobState == JobState::Loaded || jobState == JobState::Completed;
    const bool resume = paused || (running && status.state == GrblState::Hold);

    playPauseButton.setText(resume ? "Resume" : running ? "Pause" : "Start");
    playPauseButton.setIcon(running && !resume ? Lucide::Pause : Lucide::Start);
    playPauseButton.setAccent(running && !resume ? Theme::ButtonPauseBackground : Theme::ButtonPlayBackground);
    playPauseButton.setEnabled(connected && !framing &&
                               (resume ? status.state == GrblState::Hold && status.holdComplete
                                       : running ? status.state == GrblState::Run || idle
                                                 : loaded && idle));
    stopButton.setEnabled(running || paused || framing);
    framingButton.setEnabled(idle && loaded && !framing && projectBoundsValid);

    const bool canOverride = connected && (running || paused) &&
                             (status.state == GrblState::Run || status.state == GrblState::Hold);
    const bool canFeed = canOverride && status.feedOverride > 0;
    const bool canSpindle = canOverride && status.spindleOverride > 0;
    overridesButton.setEnabled(canFeed || canSpindle);
    overridesButton.setText(connected ? "F" + String(static_cast<int>(status.feedRate)) +
                                       "  S" + String(static_cast<int>(status.spindleSpeed)) : String("F--  S--"));
    for (auto* button : {&feedDown, &feedReset, &feedUp})
        button->setEnabled(canFeed);
    for (auto* button : {&spindleDown, &spindleReset, &spindleUp})
        button->setEnabled(canSpindle);

    feedReset.setText(status.feedOverride ? String(status.feedOverride) + "%" : String("--"));
    spindleReset.setText(status.spindleOverride ? String(status.spindleOverride) + "%" : String("--"));
    feedLabel.setText("Feed " + String(static_cast<int>(status.feedRate)));
    spindleLabel.setText("Spindle " + String(static_cast<int>(status.spindleSpeed)));
    position.setPositionStatus(status, connected);
    elapsedTimeLabel.setText(formatElapsed(elapsedSeconds));
    gcodePreview.setCursor(connected && status.positionValid && status.workPosition, status.x, status.y);

    const float percent = lines ? line * 100.0f / lines : fileSize ? filePosition * 100.0f / fileSize : 0.0f;
    const float bounded = constrain(percent, 0.0f, 100.0f);
    jobProgress.setValue(bounded);
    jobProgressPercentage.setText(String(static_cast<int>(bounded)) + "%");
    gcodePreview.setProgress(bounded);
}

bool HomeScreen::hasValidProjectBounds() const { return projectBoundsValid; }
