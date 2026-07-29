#include "Terminal/Terminal.h"

extern "C" {

namespace Infinity
{

    void kernel_main()
    {
        Terminal terminal;

        terminal.Init();
        terminal.SetMode(Terminal::Mode::NewLine);
        terminal.HideCursor();
        terminal.SetColor(Terminal::Color::DarkGray, Terminal::Color::White);
        terminal.Fill(Terminal::Color::DarkGray);
        terminal.Println("InfinityOS - Experimental x86 kernel");

        while(1);
    }

}

}
