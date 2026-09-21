#pragma once

#include <stdint.h>

namespace Infinity
{
    class Terminal
    {
    public:
        enum class Color
        {
            Black = 0,
            Blue = 1,
            Green = 2,
            Cyan = 3,
            Red = 4,
            Magenta = 5,
            Brown = 6,
            LightGray = 7,
            DarkGray = 8,
            LightBlue = 9,
            LightGreen = 10,
            LightCyan = 11,
            LightRed = 12,
            Pink = 13,
            Yellow = 14,
            White = 15
        };

        enum class Mode
        {
            Rollover = 0,
            NewLine = 1
        };

    public:
        Terminal() = default;
        ~Terminal() = default;

        void Init();

        void Clear();
        void Fill(uint8_t red, uint8_t green, uint8_t blue);
        void Print(const char* text);
        void Println(const char* text = "");
        void PrintInt(int64_t value, uint32_t base = 10);

        bool SetCursor(uint32_t x, uint32_t y);

        void SetBackgroundColor(uint8_t red, uint8_t green, uint8_t blue);
        void SetForegroundColor(uint8_t red, uint8_t green, uint8_t blue);
        void SetColor(uint8_t bgRed, uint8_t bgGreen, uint8_t bgBlue, uint8_t fgRed, uint8_t fgGreen, uint8_t fgBlue);

        void SetMode(Mode mode) { m_Mode = mode; }

    private:
        void AddLine();
        void ClearLine();

        void PutChar(char character, uint32_t x, uint32_t y);
        void PutChar(char character, uint32_t x, uint32_t y, uint32_t fg, uint32_t bg);

    private:
        uint32_t m_SizeX = 80;
        uint32_t m_SizeY = 25;

        uint32_t m_CursorX = 0;
        uint32_t m_CursorY = 0;

        uint32_t m_BackgroundColor = 0;
        uint32_t m_ForegroundColor = 0xFFFFFFFF;

        Mode m_Mode = Mode::Rollover;
    };
}