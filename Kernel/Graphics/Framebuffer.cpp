#include "Framebuffer.h"

#include <Limine/limine.h>

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request s_FramebufferRequest = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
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

    void Framebuffer::SetPixel(uint64_t x, uint64_t y, uint8_t red, uint8_t green, uint8_t blue)
    {
        static_cast<uint32_t*>(s_Framebuffer->address)[y * s_Framebuffer->pitch / 4 + x] = (red << 16) | (green << 8) | blue;
    }
}
