// Candidate for 0x00A2C530 Math::CapsuleVolume. Check: python tools/daocheck.py <this file>

namespace Math {
float __cdecl SphereVolume(float radius);
float __cdecl CapsuleVolume(float length, float radius);
}

// FUNCTION: 0x00A2C530
float __cdecl Math::CapsuleVolume(float length, float radius)
{
    float fVar1;

    fVar1 = SphereVolume(radius);
    return radius * 3.1415927410125732 * radius * length + fVar1;
}
