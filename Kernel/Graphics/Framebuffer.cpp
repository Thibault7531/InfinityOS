#include "Framebuffer.h"

#include <Limine/limine.h>

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request s_FramebufferRequest = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

namespace Infinity::Graphics
{
    limine_framebuffer* Framebuffer::s_Framebuffer = nullptr;

    bool Framebuffer::Initialize()
    {
        if (s_FramebufferRequest.response == nullptr || s_FramebufferRequest.response->framebuffer_count < 1) return false;
        s_Framebuffer = s_FramebufferRequest.response->framebuffers[0];
        return true;
    }

    uint64_t Framebuffer::GetWidth()
    {
        return s_Framebuffer->width;
    }

    uint64_t Framebuffer::GetHeight()
    {
        return s_Framebuffer->height;
    }

    uint64_t Framebuffer::GetPitch()
    {
        return s_Framebuffer->pitch;
    }

    void Framebuffer::Clear()
    {
        for (uint64_t y = 0; y < s_Framebuffer->height; y++)
        {
            for (uint64_t x = 0; x < s_Framebuffer->width; x++)
            {
                SetPixel(x, y, 0, 0, 0);
            }
        }
    }

    void Framebuffer::Fill(uint32_t color)
    {
        for (uint64_t y = 0; y < s_Framebuffer->height; y++)
        {
            for (uint64_t x = 0; x < s_Framebuffer->width; x++)
            {
                SetPixel(x, y, color);
            }
        }
    }

    void Framebuffer::ShiftUp(uint64_t pixels)
    {
        for (uint64_t y = 0; y < s_Framebuffer->height - pixels; y++)
        {
            for (uint64_t x = 0; x < s_Framebuffer->width; x++)
            {
                static_cast<uint32_t*>(s_Framebuffer->address)[y * s_Framebuffer->pitch / 4 + x] = static_cast<uint32_t*>(s_Framebuffer->address)[(y + pixels) * s_Framebuffer->pitch / 4 + x];
            }
        }
        for (uint64_t y = s_Framebuffer->height - pixels; y < s_Framebuffer->height; y++)
        {
            for (uint64_t x = 0; x < s_Framebuffer->width; x++)
            {
                SetPixel(x, y, 0, 0, 0);
            }
        }
    }

    void Framebuffer::SetPixel(uint64_t x, uint64_t y, uint32_t color)
    {
        static_cast<uint32_t*>(s_Framebuffer->address)[y * s_Framebuffer->pitch / 4 + x] = color;
    }

    void Framebuffer::SetPixel(uint64_t x, uint64_t y, uint8_t red, uint8_t green, uint8_t blue)
    {
        SetPixel(x, y, (red << 16) | (green << 8) | blue);
    }
}
