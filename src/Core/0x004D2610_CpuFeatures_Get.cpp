#include "CpuFeatures.h"

// FUNCTION: 0x004D2610
void* CpuFeatures::Get()
{
    static CpuFeatures s_instance;
    return &s_instance;
}
