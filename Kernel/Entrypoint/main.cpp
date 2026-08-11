#include "Assembly/CPU.h"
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

        if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false)
        {
            Assembly::Halt();
        }
        if (!Graphics::Framebuffer::Initialize())
        {
            Assembly::Halt();
        }

        uint64_t width = Graphics::Framebuffer::GetWidth();
        uint64_t height = Graphics::Framebuffer::GetHeight();
        uint64_t pitch = Graphics::Framebuffer::GetPitch();
        for (uint64_t y = 0; y < height; y++)
        {
            for (uint64_t x = 0; x < width; x++)
            {
                uint64_t nX = x * 255 / width;
                uint64_t nY = y * 255 / height;
                Graphics::Framebuffer::SetPixel(x, y, 0, nY, nX);
            }
        }

        /*
        // To be reimplemented for framebuffers
        Terminal terminal;

        terminal.Init();
        terminal.SetMode(Terminal::Mode::NewLine);
        terminal.HideCursor();
        terminal.SetColor(Terminal::Color::DarkGray, Terminal::Color::White);
        terminal.Fill(Terminal::Color::DarkGray);
        terminal.Println("InfinityOS - Experimental x86 kernel");

        // For Arm testing
        volatile uint8_t* uart = reinterpret_cast<uint8_t*>(0x09000000);

        *uart = 'A';
        uart++;
        *uart = 'B';
        **/

        while(true);
    }

}

}
