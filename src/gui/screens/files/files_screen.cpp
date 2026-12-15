#include "files_screen.h"
#include "../../../i18n/translations.h"

namespace
{
    bool isGCodeFile(const String& filename)
    {
        String lower = filename;
        lower.toLowerCase();

        return lower.endsWith(".nc") ||
               lower.endsWith(".gcode") ||
               // CH376S enumerates FAT long names through their 8.3 alias.
               // A .gcode file therefore arrives as e.g. PART.GCO.
               lower.endsWith(".gco") ||
               lower.endsWith(".ngc") ||
               lower.endsWith(".tap") ||
               lower.endsWith(".cnc") ||
               lower.endsWith(".gc") ||
               lower.endsWith(".g");
    }
}

FilesScreen::FilesScreen(StorageManager& storageManager)
    : storage(storageManager),

      pathLabel(Rect{8, 77, 304, 17}, "/", Theme::TextSecondary, 1, Theme::Background, true),

      backButton(
          Rect{264, 36, 48, 37},
          Icons::Back, Icons::HEADER_WIDTH, Icons::HEADER_HEIGHT,
          Theme::Background,
          Theme::Text,
          false),

      sdTabButton(Rect{8, 36, 112, 37}, "SD"),
      usbTabButton(Rect{128, 36, 112, 37}, "USB"),

      fileList(Rect{8, 96, 304, 94}, 44)
{
    backButton.setOnPress([this]() {
        if (currentPath == "/")
            return;

        int lastSlash = currentPath.lastIndexOf('/', currentPath.length() - 2);
        currentPath = (lastSlash <= 0) ? "/" : currentPath.substring(0, lastSlash + 1);

        loadDirectory(currentPath);
    });

    fileList.setOnSelect([this](const FileEntry& entry) {
        if (entry.type == FileEntryType::Folder)
        {
            currentPath += entry.name + "/";
            loadDirectory(currentPath);
        }
        else
        {
            if (onFileSelected)
                onFileSelected(currentPath + entry.name);
        }
    });

    sdTabButton.setSelected(true);

    sdTabButton.setOnPress([this]() {
        currentSource = StorageSource::SD;
        sdTabButton.setSelected(true);
        usbTabButton.setSelected(false);
        currentPath = "/";
        loadDirectory(currentPath);
    });

    usbTabButton.setOnPress([this]() {
        currentSource = StorageSource::USB;
        sdTabButton.setSelected(false);
        usbTabButton.setSelected(true);
        currentPath = "/";
        loadDirectory(currentPath);
    });

}

void FilesScreen::onEnter()
{
    widgets = { &sdTabButton, &backButton, &pathLabel, &fileList };
    if (storage.Ch376Available())
        widgets.push_back(&usbTabButton);

    IScreen::onEnter();
    loadDirectory(currentPath);
}

void FilesScreen::loadDirectory(const String& path)
{
    pathLabel.setText(path);

    IStorageDriver& driver = storage.getDriver(currentSource);

    if (driver.isBusy())
    {
        pathLabel.setText(tr(StringId::Storage_Busy));
        fileList.clear();
        return;
    }

    if (!driver.isAvailable())
    {
        pathLabel.setText(tr(StringId::Storage_Not_Available));
        fileList.clear();
        return;
    }

    auto entries = driver.listDir(path);

    FileEntry mapped[FileListWidget::MAX_ITEMS];
    uint8_t count = 0;

    for (auto& e : entries)
    {
        bool include = e.isDirectory || isGCodeFile(e.name);

        if (include && count < FileListWidget::MAX_ITEMS)
        {
            mapped[count].name = e.name;
            mapped[count].type = e.isDirectory ? FileEntryType::Folder : FileEntryType::File;
            count++;
        }
    }

    fileList.setEntries(mapped, count);
}

void FilesScreen::setOnFileSelected(FileSelectedCallback callback)
{
    onFileSelected = callback;
}
