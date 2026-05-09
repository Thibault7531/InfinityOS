#pragma once

#include <cstdint>

namespace Infinity
{
    class Terminal
    {
    public:
        Terminal() = default;
        ~Terminal() = default;

        void Init();

        void Clear();
        void Print(const char* text);
        void Println(const char* text);

        bool SetCursor(uint32_t x, uint32_t y);
        void SetCursorShape(uint8_t start, uint8_t end);
        void ShowCursor();
        void HideCursor();

    private:
        volatile char* m_Address = reinterpret_cast<volatile char*>(0xb8000);

        uint32_t m_SizeX = 80;
        uint32_t m_SizeY = 25;

        uint32_t m_CursorX = 0;
        uint32_t m_CursorY = 0;

        uint8_t m_CursorStart = 14;
        uint8_t m_CursorEnd = 15;
    };
}