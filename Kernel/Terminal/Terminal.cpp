#include "Terminal.h"

#include "Assembly/IO.h"

namespace Infinity
{
    void Terminal::Init()
    {
        Clear();
        ShowCursor();
    }

    void Terminal::Clear()
    {
        for (uint32_t i = 0; i < m_SizeY; i++)
        {
            for (uint32_t j = 0; j < m_SizeX; j++)
            {
                m_Address[2 * (i*m_SizeX + j)] = ' ';
                m_Address[2 * (i*m_SizeX + j) + 1] = 0x07;
            }
        }
    }

    void Terminal::Fill(Color color)
    {
        for (uint32_t i = 0; i < m_SizeY; i++)
        {
            for (uint32_t j = 0; j < m_SizeX; j++)
            {
                m_Address[2 * (i*m_SizeX + j)] = ' ';
                m_Address[2 * (i*m_SizeX + j) + 1] = static_cast<uint8_t>(m_ForegroundColor) | static_cast<uint8_t>(color) << 4;
            }
        }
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
                m_Address[2 * (m_CursorY*m_SizeX + m_CursorX)] = *text;
                m_Address[2 * (m_CursorY*m_SizeX + m_CursorX) + 1] = static_cast<uint8_t>(m_ForegroundColor) | static_cast<uint8_t>(m_BackgroundColor) << 4;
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

    bool Terminal::SetCursor(uint32_t x, uint32_t y)
    {
        if (x >= m_SizeX || y >= m_SizeY)
            return false;
        m_CursorX = x;
        m_CursorY = y;

        uint16_t pos = y * m_SizeX + x;
        Assembly::outb(0x3D4, 0X0F);
        Assembly::outb(0x3D5, (uint8_t) (pos & 0xFF));
        Assembly::outb(0x3D4, 0X0E);
        Assembly::outb(0x3D5, (uint8_t) ((pos >> 8) & 0xFF));

        return true;
    }

    void Terminal::SetCursorShape(uint8_t start, uint8_t end)
    {
        m_CursorStart = start;
        m_CursorEnd = end;
    }

    void Terminal::ShowCursor()
    {
        Assembly::outb(0x3D4, 0X0A);
        Assembly::outb(0x3D5, (Assembly::inb(0X3D5) & 0xC0) | m_CursorStart);
        Assembly::outb(0x3D4, 0X0B);
        Assembly::outb(0x3D5, (Assembly::inb(0X3D5) & 0xE0) | m_CursorEnd);
    }

    void Terminal::HideCursor()
    {
        Assembly::outb(0x3D4, 0X0A);
        Assembly::outb(0x3D5, 0X20);
    }

    void Terminal::SetBackgroundColor(Color color)
    {
        m_BackgroundColor = color;
    }

    void Terminal::SetForegroundColor(Color color)
    {
        m_ForegroundColor = color;
    }

    void Terminal::SetColor(Color bg, Color fg)
    {
        m_BackgroundColor = bg;
        m_ForegroundColor = fg;
    }

    void Terminal::AddLine()
    {
        for (uint32_t i = 0; i < m_SizeY - 1; i++)
        {
            for (uint32_t j = 0; j < m_SizeX; j++)
            {
                m_Address[2 * (i*m_SizeX + j)] = m_Address[2 * ((i+1)*m_SizeX + j)];
                m_Address[2 * (i*m_SizeX + j) + 1] = m_Address[2 * ((i+1)*m_SizeX + j) + 1];
            }
        }
        for (uint32_t i = 0; i < m_SizeX; i++)
        {
            m_Address[2 * ((m_SizeY - 1)*m_SizeX + i)] = ' ';
            m_Address[2 * ((m_SizeY - 1)*m_SizeX + i) + 1] = static_cast<uint8_t>(m_BackgroundColor) << 4;
        }
    }

    void Terminal::ClearLine()
    {
        for (uint32_t i = 0; i < m_SizeX; i++)
        {
            m_Address[2 * (m_CursorY*m_SizeX + i)] = ' ';
            m_Address[2 * (m_CursorY*m_SizeX + i) + 1] = static_cast<uint8_t>(m_BackgroundColor) << 4;
        }
    }
}
