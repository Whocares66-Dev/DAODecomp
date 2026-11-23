// Candidate for 0x004D25E0 CpuFeatures::Detect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CpuFeatures.h"

// FUNCTION: 0x004D25E0
void CpuFeatures::Detect()
{
    hasSSE = DetectSSE();
    hasSSE2 = DetectSSE2();
}
