struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0), w(0) {}
};

namespace GraphicsStructures {
void* __cdecl GetZeroVector4();
}

// FUNCTION: 0x0055F340
void* __cdecl GraphicsStructures::GetZeroVector4(void)
{
    static Vector4f s_zero;
    return &s_zero;
}
