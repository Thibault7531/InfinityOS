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
        void Fill(Color color);
        void Print(const char* text);
        void Println(const char* text);

        bool SetCursor(uint32_t x, uint32_t y);
        void SetCursorShape(uint8_t start, uint8_t end);
        void ShowCursor();
        void HideCursor();

        void SetBackgroundColor(Color color);
        void SetForegroundColor(Color color);
        void SetColor(Color bg, Color fg);

        void SetMode(Mode mode) { m_Mode = mode; }

    private:
        void AddLine();
        void ClearLine();

    private:
        volatile char* m_Address = reinterpret_cast<volatile char*>(0xb8000);

        uint32_t m_SizeX = 80;
        uint32_t m_SizeY = 25;

        uint32_t m_CursorX = 0;
        uint32_t m_CursorY = 0;

        uint8_t m_CursorStart = 14;
        uint8_t m_CursorEnd = 15;

        Color m_BackgroundColor = Color::Black;
        Color m_ForegroundColor = Color::LightGray;

        Mode m_Mode = Mode::Rollover;
    };
}