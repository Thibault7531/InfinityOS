#include "Core/Assembly/CPU.h"

namespace Infinity::Assembly
{
    void Halt()
    {
        asm volatile("wfe");
    }
}
