#pragma once

#include <Arduino.h>

namespace Theme
{
    constexpr uint16_t RGB565(uint32_t rgb888)
    {
        uint8_t r = (rgb888 >> 16) & 0xFF;
        uint8_t g = (rgb888 >> 8) & 0xFF;
        uint8_t b = rgb888 & 0xFF;

        return
            ((r & 0xF8) << 8) |
            ((g & 0xFC) << 3) |
            (b >> 3);
    }

    constexpr uint16_t Background = RGB565(0x14171B);

    constexpr uint16_t Panel = RGB565(0x20242A);

    constexpr uint16_t JobPanel = RGB565(0x363D46);

    constexpr uint16_t SidebarBackground = RGB565(0x20242A);

    constexpr uint16_t SidebarBorderSelected = RGB565(0x65D69A);

    constexpr uint16_t SidebarSelected = RGB565(0x263B32);

    constexpr uint16_t Text = RGB565(0xF0F3F6);

    constexpr uint16_t AxisX = RGB565(0xF47E85);
    constexpr uint16_t AxisY = RGB565(0x65D69A);
    constexpr uint16_t AxisZ = RGB565(0x80B7F6);

    constexpr uint16_t TextBlack = RGB565(0x101014);

    constexpr uint16_t TextSecondary = RGB565(0xADB7C4);

    constexpr uint16_t Border = RGB565(0x353C45);

    constexpr uint16_t Success = RGB565(0x65D69A);
    constexpr uint16_t Warning = RGB565(0xEAB85C);
    constexpr uint16_t Error = RGB565(0xF05860);

    constexpr uint16_t ButtonPlayBackground = RGB565(0x216549);
    constexpr uint16_t ButtonPauseBackground = RGB565(0x675123);
    constexpr uint16_t ButtonStopBackground = RGB565(0x682D33);

    constexpr uint16_t Progress = RGB565(0x65D69A);
    constexpr uint16_t Progress2 = RGB565(0x80B7F6);
    constexpr uint16_t Progress3 = RGB565(0x55C6D9);
    constexpr uint16_t Progress4 = RGB565(0xEAB85C);
}
