// Candidate for 0x004D2600 CpuFeatures::CpuFeatures. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CpuFeatures.h"

// FUNCTION: 0x004D2600
CpuFeatures::CpuFeatures()
{
    Detect();
}
