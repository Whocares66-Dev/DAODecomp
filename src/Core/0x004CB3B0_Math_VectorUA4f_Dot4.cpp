// Candidate for 0x004CB3B0 Math::VectorUA4f::Dot4.

namespace Math {
class VectorUA4f {
public:
    static float __cdecl Dot4(float* a, float* b);
};
}

// FUNCTION: 0x004CB3B0
float __cdecl Math::VectorUA4f::Dot4(float* a, float* b)
{
    return a[1] * b[1] + *a * *b + a[2] * b[2] + a[3] * b[3];
}
