// Candidate for 0x004EDDE0 Math::IsWithinTolerance.

namespace Math {
int __cdecl IsWithinTolerance(float a, float b, float tol);
}

// FUNCTION: 0x004EDDE0
int __cdecl Math::IsWithinTolerance(float a, float b, float tol)
{
    if (!(tol + a < b) && a - tol <= b) {
        return 1;
    }
    return 0;
}
