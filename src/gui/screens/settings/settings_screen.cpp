#include "settings_screen.h"
#include "../../core/layout.h"
#include "../../../i18n/translations.h"


static const char *LANGUAGE_OPTIONS[] = {"Espanol", "English", "Italiano", "Deutsch"};
static constexpr uint8_t LANGUAGE_COUNT = sizeof(LANGUAGE_OPTIONS) / sizeof(LANGUAGE_OPTIONS[0]);

SettingsScreen::SettingsScreen(WifiManager &wifiManager, GrblController &grblController, AppSettingsManager &appSettingsManager, StorageManager &storageManager)
    : // Menu principal
      aboutRow(Rect{8, 39, 148, 70}, tr(StringId::Settings_About)),
      wifiRow(Rect{164, 39, 148, 70}, tr(StringId::Settings_Wifi)),
      machineRow(Rect{8, 117, 148, 70}, tr(StringId::Settings_Machine)),
      controlRow(Rect{164, 117, 148, 70}, tr(StringId::Settings_Control)),

      // Acerca del dispositivo
      aboutBackButton(
          Rect{8, 36, 44, 38},
          Icons::Back, Icons::HEADER_WIDTH, Icons::HEADER_HEIGHT,
          Theme::Background, Theme::Text, false),
      aboutTitleLabel(Rect{58, 44, 246, 22}, tr(StringId::Settings_About), Theme::Text, 2, Theme::Background, false),
      aboutScrollPanel(Rect{8, 78, 304, 112}),
      aboutContent(grblController, wifiManager, storageManager),

      // Wi-Fi
      wifiBackButton(
          Rect{8, 36, 44, 38},
          Icons::Back, Icons::HEADER_WIDTH, Icons::HEADER_HEIGHT,
          Theme::Background, Theme::Text, false),
      wifiTitleLabel(Rect{58, 44, 106, 22}, tr(StringId::Settings_Wifi), Theme::Text, 2, Theme::Background, false),
      wifiStatusLabel(Rect{8, 78, 304, 18}, tr(StringId::Settings_NotConnected), Theme::TextSecondary, 2, Theme::Background, false),
      otaLabel(Rect{8, 98, 232, 36}, "Wireless firmware updates", Theme::Text, 2, Theme::Background, false),
      otaToggle(Rect{248, 98, 56, 36}, false),
      wifiScanButton(Rect{176, 36, 136, 38}, tr(StringId::Settings_ScanNetworks)),
      forgetNetworkButton(Rect{176, 36, 136, 38}, tr(StringId::Settings_ForgetNetwork)),

      // Machine
      machineBackButton(
          Rect{8, 36, 44, 38},
          Icons::Back, Icons::HEADER_WIDTH, Icons::HEADER_HEIGHT,
          Theme::Background, Theme::Text, false),
      machineTitleLabel(Rect{58, 44, 246, 22}, tr(StringId::Settings_Machine), Theme::Text, 2, Theme::Background, false),

      // Control
      controlBackButton(
          Rect{8, 36, 44, 38},
          Icons::Back, Icons::HEADER_WIDTH, Icons::HEADER_HEIGHT,
          Theme::Background, Theme::Text, false),
      controlTitleLabel(Rect{58, 44, 246, 22}, tr(StringId::Settings_Control), Theme::Text, 2, Theme::Background, false),
      jogFeedRow(Rect{0, 0, 296, 44}, tr(StringId::Settings_JogSpeed)),
      framingFeedRow(Rect{0, 0, 296, 44}, tr(StringId::Settings_FramingSpeed)),
      safeZRow(Rect{0, 0, 296, 44}, tr(StringId::Settings_SafeZ)),
      previewLabel(Rect{0, 0, 232, 44}, tr(StringId::Settings_GcodePreview), Theme::Text, 2, Theme::Background, false),
      previewToggle(Rect{0, 0, 56, 44}, true),
      framingLabel(Rect{0, 0, 232, 44}, tr(StringId::Settings_Framing), Theme::Text, 2, Theme::Background, false),
      framingToggle(Rect{0, 0, 56, 44}, true),
      jobRecoveryLabel(Rect{0, 0, 232, 44}, tr(StringId::Settings_JobRecovery), Theme::Text, 2, Theme::Background, false),
      jobRecoveryToggle(Rect{0, 0, 56, 44}, false),
      languageRow(Rect{0, 0, 296, 44}, tr(StringId::Settings_Language)),
      controlScrollPanel(Rect{8, 78, 304, 112}),
      screenSleepLabel(Rect{0, 0, 232, 44}, tr(StringId::Settings_ScreenSleep), Theme::Text, 2, Theme::Background, false),
      screenSleepToggle(Rect{0, 0, 56, 44}, false),
      screenSleepMinutesRow(Rect{0, 0, 296, 44}, tr(StringId::Settings_ScreenSleepMinutes)),
      buzzerLabel(Rect{0, 0, 232, 44}, tr(StringId::Settings_Buzzer), Theme::Text, 2, Theme::Background, false),
      buzzerToggle(Rect{0, 0, 56, 44}, true),

      // Wifi manager
      wifi(wifiManager),
      networkList(Rect{8, 152, 304, 44}, 44),
      wifiDetailLabel(Rect{8, 134, 304, 16}, "", Theme::TextSecondary, 1, Theme::Background, true),
      passwordKeyboard(Rect{0, 0, 320, 240}),

      // Grbl
      grbl(grblController),
      grblSettingsList(Rect{8, 78, 304, 112}, grbl, 44),

      // App settings
      appSettings(appSettingsManager),

      numericPad(Rect{0, 0, 320, 240}),
      enumPicker(Rect{0, 0, 320, 240})
{
    // MENU DIRECTIONS
    aboutRow.setOnPress([this]()
                        { switchToPage(SettingsPage::About); });
    wifiRow.setOnPress([this]()
                       { switchToPage(SettingsPage::Wifi); });
    machineRow.setOnPress([this]()
                          { switchToPage(SettingsPage::Machine); });
    controlRow.setOnPress([this]()
                          { switchToPage(SettingsPage::Control); });

    aboutBackButton.setOnPress([this]()
                               { switchToPage(SettingsPage::Menu); });
    wifiBackButton.setOnPress([this]()
                              { switchToPage(SettingsPage::Menu); });
    machineBackButton.setOnPress([this]()
                                 { switchToPage(SettingsPage::Menu); });
    controlBackButton.setOnPress([this]()
                                 { switchToPage(SettingsPage::Menu); });

    // About Device
    aboutContent.attachTo(aboutScrollPanel);

    // WIFI

    wifiScanButton.setOnPress([this]()
                              {
        wifi.startScan();
        wifiStatusLabel.setText(tr(StringId::Settings_Scanning)); });

    forgetNetworkButton.setOnPress([this]()
                                   {
        wifi.forgetSavedNetwork();
        wifiStatusLabel.setText(tr(StringId::Settings_AccessPointMode));
        wifiDetailLabel.setText("");
        networkList.clear(); });

    otaToggle.setState(appSettings.isOtaEnabled());
    otaToggle.setOnChange([this](bool enabled) { appSettings.setOtaEnabled(enabled); });

    networkList.setOnSelect([this](const WifiNetworkEntry &entry)
                            {
        if (entry.encrypted)
        {
            pendingSsid = entry.ssid;
            passwordKeyboard.show(tr(StringId::Settings_Password) + entry.ssid);
        }
        else
        {
            wifi.connect(entry.ssid, "", true);
            wifiStatusLabel.setText(tr(StringId::Settings_Connecting));
            wifiDetailLabel.setText(entry.ssid);
        } });

    passwordKeyboard.setOnSubmit([this](const String &password)
                                 {
        wifi.connect(pendingSsid, password, true);
        wifiStatusLabel.setText(tr(StringId::Settings_Connecting_To)); 
        wifiDetailLabel.setText(pendingSsid + "..."); });

    passwordKeyboard.setOnCancel([this]() {});

    // Machine
    grblSettingsList.setOnSelect([this](const GrblSettingDef &def, float currentValue)
                                 {
        editingSettingIndex = def.index;

        if (def.type == GrblSettingType::Toggle)
        {
            grbl.setSetting(def.index, currentValue > 0.5f ? 0.0f : 1.0f);
            grblSettingsList.refresh();
        }
        else if (def.type == GrblSettingType::Enum)
        {
            static const char* resolvedLabels[8];
            for (uint8_t i = 0; i < def.enumCount; i++)
                resolvedLabels[i] = tr(def.enumLabelIds[i]);

            enumPickerTarget = EnumPickerTarget::GrblSetting;
            enumPicker.show(tr(def.nameId), resolvedLabels, def.enumCount, (uint8_t)currentValue);
        }
        else
        {
            numericPadTarget = NumericPadTarget::GrblSetting;
            numericPad.show(tr(def.nameId), currentValue);
        } });

    // Control
    jogFeedRow.setValue(String((int)appSettings.getJogFeedRate()) + " mm/min");
    jogFeedRow.setOnPress([this]()
                          {
        numericPadTarget = NumericPadTarget::JogFeed;
        numericPad.show(tr(StringId::Settings_Modal_JogSpeed), appSettings.getJogFeedRate()); });

    framingFeedRow.setValue(String((int)appSettings.getFramingFeedRate()) + " mm/min");
    framingFeedRow.setOnPress([this]()
                              {
        numericPadTarget = NumericPadTarget::FramingFeed;
        numericPad.show(tr(StringId::Settings_Modal_FramingSpeed), appSettings.getFramingFeedRate()); });

    safeZRow.setValue(String(appSettings.getSafeZHeight(), 1) + " mm");
    safeZRow.setOnPress([this]()
                        {
        numericPadTarget = NumericPadTarget::SafeZ;
        numericPad.show(tr(StringId::Settings_SafeZ), appSettings.getSafeZHeight()); });

    previewToggle.setState(appSettings.isGcodePreviewEnabled());
    previewToggle.setOnChange([this](bool state)
                              { appSettings.setGcodePreviewEnabled(state); });

    framingToggle.setState(appSettings.isFramingEnabled());
    framingToggle.setOnChange([this](bool state) { appSettings.setFramingEnabled(state); });

    jobRecoveryToggle.setState(appSettings.isJobRecoveryEnabled());
    jobRecoveryToggle.setOnChange([this](bool state)
                                  { appSettings.setJobRecoveryEnabled(state); });

    buzzerToggle.setState(appSettings.isBuzzerEnabled());
    buzzerToggle.setOnChange([this](bool state) {
        appSettings.setBuzzerEnabled(state);
        if (onBuzzerChanged) onBuzzerChanged(state); 
    });

    screenSleepToggle.setState(appSettings.isScreenSleepEnabled());
    screenSleepToggle.setOnChange([this](bool state) {
        appSettings.setScreenSleepEnabled(state);
    });

    screenSleepMinutesRow.setValue(String(appSettings.getScreenSleepMinutes()) + " min");
    screenSleepMinutesRow.setOnPress([this]() {
        numericPadTarget = NumericPadTarget::ScreenSleepMinutes;
        numericPad.show(tr(StringId::Settings_ScreenSleepMinutes), appSettings.getScreenSleepMinutes());
    });

    languageRow.setValue(LANGUAGE_OPTIONS[(int)appSettings.getLanguage()]);
    languageRow.setOnPress([this]() {
        enumPickerTarget = EnumPickerTarget::Language;
        enumPicker.show(tr(StringId::Settings_Language), LANGUAGE_OPTIONS, LANGUAGE_COUNT, (uint8_t)appSettings.getLanguage()); 
    });

    controlScrollPanel.addChild(&jogFeedRow, 0, 0);
    controlScrollPanel.addChild(&framingFeedRow, 0, 48);
    controlScrollPanel.addChild(&safeZRow, 0, 96);
    controlScrollPanel.addChild(&previewLabel, 0, 144);
    controlScrollPanel.addChild(&previewToggle, 240, 144);
    controlScrollPanel.addChild(&framingLabel, 0, 192);
    controlScrollPanel.addChild(&framingToggle, 240, 192);
    controlScrollPanel.addChild(&jobRecoveryLabel, 0, 240);
    controlScrollPanel.addChild(&jobRecoveryToggle, 240, 240);
    controlScrollPanel.addChild(&buzzerLabel, 0, 288);
    controlScrollPanel.addChild(&buzzerToggle, 240, 288);
    controlScrollPanel.addChild(&screenSleepLabel, 0, 336);
    controlScrollPanel.addChild(&screenSleepToggle, 240, 336);
    controlScrollPanel.addChild(&screenSleepMinutesRow, 0, 384);
    controlScrollPanel.addChild(&languageRow, 0, 432);

    // general

    numericPad.setOnSubmit([this](float value)
                           {
        switch (numericPadTarget)
        {
            case NumericPadTarget::GrblSetting:
                grbl.setSetting(editingSettingIndex, value);
                grblSettingsList.refresh();
                break;

            case NumericPadTarget::JogFeed:
                appSettings.setJogFeedRate(value);
                jogFeedRow.setValue(String((int)value) + " mm/min");
                break;

            case NumericPadTarget::FramingFeed:
                appSettings.setFramingFeedRate(value);
                framingFeedRow.setValue(String((int)value) + " mm/min");
                break;

            case NumericPadTarget::SafeZ:
                appSettings.setSafeZHeight(value);
                safeZRow.setValue(String(value, 1) + " mm");
                break;

            case NumericPadTarget::ScreenSleepMinutes:
            {
                uint16_t minutes = (uint16_t)max(1.0f, roundf(value));
                appSettings.setScreenSleepMinutes(minutes);
                screenSleepMinutesRow.setValue(String(minutes) + " min");
                break;
            }
        } });

    numericPad.setOnCancel([this]() {});

    enumPicker.setOnSubmit([this](uint8_t index)
                           {
        switch (enumPickerTarget)
        {
            case EnumPickerTarget::GrblSetting:
                grbl.setSetting(editingSettingIndex, (float)index);
                grblSettingsList.refresh();
                break;

            case EnumPickerTarget::Language:
                appSettings.setLanguage((AppLanguage)index);
                languageRow.setValue(LANGUAGE_OPTIONS[index]); 
                if (onLanguageChanged) onLanguageChanged();
                break;
        } });

    // ---------- widgets control--------------

    menuWidgets = {&aboutRow, &wifiRow, &machineRow, &controlRow};

    aboutWidgets = {
        &aboutBackButton, &aboutTitleLabel,
        &aboutScrollPanel
    };

    wifiWidgets = {
        &wifiBackButton, &wifiTitleLabel,
        &wifiStatusLabel, &otaLabel, &otaToggle, &wifiDetailLabel,
        &networkList};

    machineWidgets = {
        &machineBackButton, &machineTitleLabel,
        &grblSettingsList};

    controlWidgets = {
        &controlBackButton, &controlTitleLabel,
        &controlScrollPanel};

    widgets = menuWidgets;
}

void SettingsScreen::switchToPage(SettingsPage page)
{
    currentPage = page;

    if (page == SettingsPage::About)
        aboutContent.refresh();

    if (page == SettingsPage::Wifi)
    {
        wifiWidgets = {&wifiBackButton, &wifiTitleLabel, &wifiStatusLabel,
                       &otaLabel, &otaToggle, &wifiDetailLabel};

        if (wifi.getMode() == WifiMode::Connected)
            wifiWidgets.push_back(&forgetNetworkButton);
        else
            wifiWidgets.push_back(&wifiScanButton);

        wifiWidgets.push_back(&networkList);
    }

    switch (page)
    {
    case SettingsPage::Menu:
        widgets = menuWidgets;
        break;
    case SettingsPage::About:
        widgets = aboutWidgets;
        break;
    case SettingsPage::Wifi:
        widgets = wifiWidgets;
        break;
    case SettingsPage::Machine:
        widgets = machineWidgets;
        break;
    case SettingsPage::Control:
        widgets = controlWidgets;
        break;
    }

    needsClear = true;
    invalidateAll();
}

void SettingsScreen::draw(DisplayManager &display)
{
    if (needsClear)
    {
        display.fillRect(Layout::Content.x, Layout::Content.y, Layout::Content.width,
                         Layout::Content.height, Theme::Background);
        needsClear = false;
    }

    IScreen::draw(display);
}

void SettingsScreen::refreshNetworkList()
{
    const auto &networks = wifi.getNetworks();
    uint8_t count = min((uint8_t)networks.size(), (uint8_t)WifiNetworkListWidget::MAX_ITEMS);

    WifiNetworkEntry entries[WifiNetworkListWidget::MAX_ITEMS];
    for (uint8_t i = 0; i < count; i++)
        entries[i] = {networks[i].ssid, networks[i].rssi, networks[i].encrypted};

    networkList.setEntries(entries, count);
}

void SettingsScreen::update()
{
    IScreen::update();

    static bool wasScanning = false;
    bool isScanning = wifi.isScanning();

    if (wasScanning && !isScanning)
        refreshNetworkList();

    wasScanning = isScanning;

    static WifiMode lastMode = WifiMode::Disconnected;
    WifiMode currentMode = wifi.getMode();

    if (currentMode == WifiMode::Connected)
    {
        wifiStatusLabel.setText(tr(StringId::Settings_Connected));
        wifiDetailLabel.setText(wifi.getConnectedSSID() + "  " + wifi.getIP() +
                                (appSettings.isOtaEnabled() ? "  OTA" : ""));
    }
    else if (currentMode == WifiMode::Connecting)
    {
        wifiStatusLabel.setText(tr(StringId::Settings_Connecting));
    }
    else if (currentMode == WifiMode::AccessPoint)
    {
        wifiStatusLabel.setText(tr(StringId::Settings_AccessPointMode));
        wifiDetailLabel.setText(String("CNC-Controller  ") + wifi.getIP() +
                                (appSettings.isOtaEnabled() ? "  OTA" : ""));
    }
    else if (currentMode == WifiMode::Scanning)
    {
        wifiStatusLabel.setText(tr(StringId::Settings_Scanning));
    }

    if (currentMode != lastMode && currentPage == SettingsPage::Wifi)
    {
        wifiWidgets = {&wifiBackButton, &wifiTitleLabel, &wifiStatusLabel,
                       &otaLabel, &otaToggle, &wifiDetailLabel};

        if (currentMode == WifiMode::Connected)
            wifiWidgets.push_back(&forgetNetworkButton);
        else
            wifiWidgets.push_back(&wifiScanButton);

        wifiWidgets.push_back(&networkList);

        widgets = wifiWidgets;
        invalidateAll();
    }

    lastMode = currentMode;
}

void SettingsScreen::onEnter()
{
    IScreen::onEnter();
    
    jogFeedRow.setValue(String((int)appSettings.getJogFeedRate()) + " mm/min");
    framingFeedRow.setValue(String((int)appSettings.getFramingFeedRate()) + " mm/min");
    safeZRow.setValue(String(appSettings.getSafeZHeight(), 1) + " mm");
    previewToggle.setState(appSettings.isGcodePreviewEnabled());
    framingToggle.setState(appSettings.isFramingEnabled());
    jobRecoveryToggle.setState(appSettings.isJobRecoveryEnabled());
    buzzerToggle.setState(appSettings.isBuzzerEnabled());
    screenSleepToggle.setState(appSettings.isScreenSleepEnabled());
    screenSleepMinutesRow.setValue(String(appSettings.getScreenSleepMinutes()) + " min");
    languageRow.setValue(LANGUAGE_OPTIONS[(int)appSettings.getLanguage()]);
}

void SettingsScreen::setOnLanguageChanged(LanguageChangeCallback callback)
{
    onLanguageChanged = callback;
}

void SettingsScreen::setOnBuzzerChanged(BoolChangeCallback callback)
{
    onBuzzerChanged = callback;
}
