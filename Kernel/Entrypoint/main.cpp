#include "../Terminal/Terminal.h"

extern "C" {

namespace Infinity
{

    void kernel_main()
    {
        Terminal terminal;

        terminal.Init();
        terminal.Println("InfinityOS Experimental");

        while(1);
    }

}

}
