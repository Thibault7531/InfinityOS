#include "Core/Assembly/CPU.h"
#include "Core/GDT/GDT.h"
#include "Graphics/Framebuffer.h"
#include "Limine/limine.h"
#include "Terminal/Terminal.h"

extern "C" {

typedef void (*ctor_func_t)(void);

extern ctor_func_t __init_array_start[];
extern ctor_func_t __init_array_end[];

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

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
        if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false || !Graphics::Framebuffer::Initialize())
        {
            Assembly::Halt();
        }
        GDT::Init();

        Terminal terminal;

        terminal.Init();
        terminal.SetMode(Terminal::Mode::NewLine);
        terminal.SetColor(80, 80, 80, 255, 255, 255);
        terminal.Println("InfinityOS - Experimental cross-platform kernel");
        terminal.SetColor(0, 0, 0, 255, 255, 255);
        terminal.Println("Kernel initialized");
        terminal.Print("Testing printing integer: ");
        terminal.PrintInt(123456789);
        terminal.Println();

        while(true);
    }

}

}
