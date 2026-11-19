namespace Math {
class VectorUA4f {
public:
    static bool __cdecl Equals4(float* a, float* b);
    static bool __cdecl NotEquals4(float* a, float* b);
};
}

// FUNCTION: 0x004CB390
bool __cdecl Math::VectorUA4f::NotEquals4(float* a, float* b)
{
    return !Equals4(a, b);
}
