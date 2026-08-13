#pragma once
#include <stdint.h>

namespace Infinity::GDT
{
    struct GDTEntry
    {
        uint16_t limit_low;
        uint16_t base_low;
        uint8_t base_middle;
        uint8_t access;
        uint8_t granularity;
        uint8_t base_high;
    } __attribute__((packed));

    struct GDTPTR
    {
        uint16_t limit;
        uint64_t base;
    } __attribute__((packed));

    static GDTEntry gdt[5];
    static GDTPTR p_gtd;

    void Init();
}
