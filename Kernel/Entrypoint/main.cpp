#include "../Terminal/Terminal.h"

extern "C" {

namespace Infinity
{

    void kernel_main()
    {
        Terminal terminal;

        terminal.Init();
        terminal.HideCursor();
        terminal.SetColor(Terminal::Color::DarkGray, Terminal::Color::White);
        terminal.Fill(Terminal::Color::DarkGray);
        terminal.Println("InfinityOS - Experimental kernel");

        while(1);
    }

}

}
