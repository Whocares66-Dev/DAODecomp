// Candidate for 0x00A2C510 Math::BoxVolume. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
    float __cdecl BoxVolume(float* extents);
}

// FUNCTION: 0x00A2C510
float __cdecl Math::BoxVolume(float* extents)
{
    return extents[1] * extents[0] * extents[2];
}
