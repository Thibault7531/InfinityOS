#pragma once
#include <stdint.h>

#include "Limine/limine.h"

namespace Infinity::Graphics
{
    class Framebuffer
    {
    public:
        static bool Initialize();

        static uint64_t GetWidth();
        static uint64_t GetHeight();
        static uint64_t GetPitch();

        static void Clear();
        static void Fill(uint32_t color);
        static void ShiftUp(uint64_t pixels);

        static void SetPixel(uint64_t x, uint64_t y, uint32_t color);
        static void SetPixel(uint64_t x, uint64_t y, uint8_t red, uint8_t green, uint8_t blue);

    private:
        static limine_framebuffer* s_Framebuffer;
    };
}
