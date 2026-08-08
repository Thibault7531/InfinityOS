#include "Terminal/Terminal.h"

extern "C" {

typedef void (*ctor_func_t)(void);

extern ctor_func_t __init_array_start[];
extern ctor_func_t __init_array_end[];

namespace Infinity
{

    void kernel_init()
    {
        uintptr_t count = (uintptr_t)(__init_array_end - __init_array_start);

        for (uintptr_t i = 0; i < count; i++)
        {
            __init_array_start[i]();
        }
    }

    void kernel_main()
    {
        Terminal terminal;

        terminal.Init();
        terminal.SetMode(Terminal::Mode::NewLine);
        terminal.HideCursor();
        terminal.SetColor(Terminal::Color::DarkGray, Terminal::Color::White);
        terminal.Fill(Terminal::Color::DarkGray);
        terminal.Println("InfinityOS - Experimental x86 kernel");

        // For Arm testing
        volatile uint8_t* uart = (uint8_t*) 0x09000000;

        *uart = 'A';
        uart++;
        *uart = 'B';

        while(1);
    }

}

}
