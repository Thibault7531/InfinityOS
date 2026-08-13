#include "Core/GDT/GDT.h"

extern "C" {
    void _setGDT(Infinity::GDT::GDTPTR* gdt);
    void _reloadSegments();
}

namespace Infinity::GDT
{
    void Init()
    {
        gdt[0] = {0, 0, 0, 0, 0, 0};        // Null Descriptor
        gdt[1] = {0, 0, 0, 0x9A, 0x20, 0};  // Kernel Code Segment
        gdt[2] = {0, 0, 0, 0x92, 0, 0};     // Kernel Data Segment
        gdt[3] = {0, 0, 0, 0xF2, 0, 0};     // User Data Segment
        gdt[4] = {0, 0, 0, 0xFA, 0x20, 0};  // User Code Segment

        p_gtd.limit = sizeof(gdt) - 1;
        p_gtd.base = reinterpret_cast<uint64_t>(&gdt);

        _setGDT(&p_gtd);
        _reloadSegments();
    }
}
