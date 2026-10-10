#include "Terminal.h"

#include "Core/Assembly/IO.h"
#include "Graphics/Framebuffer.h"

#define FONT8x16_IMPLEMENTATION
#include <font8x16.h>

namespace Infinity
{
    void Terminal::Init()
    {
        m_SizeX = Graphics::Framebuffer::GetWidth()/8;
        m_SizeY = Graphics::Framebuffer::GetHeight()/16;

        Graphics::Framebuffer::Clear();
    }

    void Terminal::Clear()
    {
        Graphics::Framebuffer::Clear();
    }

    void Terminal::Fill(uint8_t red, uint8_t green, uint8_t blue)
    {
        Graphics::Framebuffer::Fill((red << 16) | (green << 8) | blue);
    }

    void Terminal::Print(const char* text)
    {
        while (*text != '\0')
        {
            if (*text == '\n')
            {
                if (!SetCursor(0, m_CursorY + 1))
                {
                    if (m_Mode == Mode::Rollover) SetCursor(0, 0);
                    else
                    {
                        AddLine();
                        SetCursor(0, m_SizeY - 1);
                    }
                }
                text++;
                ClearLine();
            }
            else
            {
                PutChar(*text, m_CursorX, m_CursorY);
                text++;

                if (!SetCursor(m_CursorX+1, m_CursorY))
                {
                    if (!SetCursor(0, m_CursorY+1))
                    {
                        if (m_Mode == Mode::Rollover) SetCursor(0, 0);
                        else
                        {
                            AddLine();
                            SetCursor(0, m_SizeY - 1);
                        }
                    }
                }
            }
        }
    }

    void Terminal::Println(const char* text)
    {
        Print(text);
        Print("\n");
    }

    void Terminal::PrintInt(int64_t value, uint32_t base)
    {
        char buffer[50];
        uint32_t i = 0;

        bool isNeg = value < 0;
        uint64_t absValue = isNeg ? -value : value;

        while (absValue != 0)
        {
            buffer[i++] = absValue%base + '0';
            absValue /= base;
        }

        if (isNeg) buffer[i++] = '-';
        buffer[i] = '\0';

        for (uint32_t t = 0; t < i/2; t++)
        {
            buffer[t] ^= buffer[i-t-1];
            buffer[i-t-1] ^= buffer[t];
            buffer[t] ^= buffer[i-t-1];
        }

        if (value == 0)
        {
            buffer[0] = '0';
            buffer[1] = '\0';
        }

        Print(reinterpret_cast<const char*>(&buffer));
    }

    bool Terminal::SetCursor(uint32_t x, uint32_t y)
    {
        if (x >= m_SizeX || y >= m_SizeY)
            return false;
        m_CursorX = x;
        m_CursorY = y;

        return true;
    }

    void Terminal::SetBackgroundColor(uint8_t red, uint8_t green, uint8_t blue)
    {
        m_BackgroundColor = (red << 16) | (green << 8) | blue;
    }

    void Terminal::SetForegroundColor(uint8_t red, uint8_t green, uint8_t blue)
    {
        m_ForegroundColor = (red << 16) | (green << 8) | blue;
    }

    void Terminal::SetColor(uint8_t bgRed, uint8_t bgGreen, uint8_t bgBlue, uint8_t fgRed, uint8_t fgGreen, uint8_t fgBlue)
    {
        SetBackgroundColor(bgRed, bgGreen, bgBlue);
        SetForegroundColor(fgRed, fgGreen, fgBlue);
    }

    void Terminal::AddLine()
    {
        Graphics::Framebuffer::ShiftUp(16);
    }

    void Terminal::ClearLine()
    {
        for (uint32_t i = 0; i < m_SizeX; i++)
        {
            PutChar(' ', i, m_CursorY, 0x0, 0x0);
        }
    }

    void Terminal::PutChar(char character, uint32_t x, uint32_t y)
    {
        PutChar(character, x, y, m_ForegroundColor, m_BackgroundColor);
    }

    void Terminal::PutChar(char character, uint32_t x, uint32_t y, uint32_t fg, uint32_t bg)
    {
        for (uint64_t ychar = 0; ychar < 16; ychar++)
        {
            for (uint64_t xchar = 0; xchar < 8; xchar++)
            {
                (font8x16[character][ychar] >> (8-xchar)) & 1 ? Graphics::Framebuffer::SetPixel(x*8 + xchar, y*16 + ychar, fg) : Graphics::Framebuffer::SetPixel(x*8 + xchar, y*16 + ychar, bg);
            }
        }
    }
}
