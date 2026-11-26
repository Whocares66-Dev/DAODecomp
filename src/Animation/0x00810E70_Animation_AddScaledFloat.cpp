// Candidate for 0x00810E70 Animation::AddScaledFloat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
void __stdcall AddScaledFloat(float *dest, float *src, float scale);
}

// FUNCTION: 0x00810E70
void __stdcall Animation::AddScaledFloat(float *dest, float *src, float scale)
{
    *dest = *src * scale + *dest;
}
