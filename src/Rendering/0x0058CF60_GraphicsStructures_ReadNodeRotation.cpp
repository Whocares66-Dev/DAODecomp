__forceinline void* operator new(unsigned int, void* p) throw() { return p; }

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    Vector4f(bool unitW);
};
}

namespace Gff4 {
class StructReader {
public:
    void* ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue);
};
}

namespace GraphicsStructures {
// FUNCTION: 0x0058CF60
bool __stdcall ReadNodeRotation(void* reader, void* node)
{
    struct B { int a, b, c, d; } tmp;
    struct O { int a, b, c, d; } buf;
    Math::Vector4f* def = new (&tmp) Math::Vector4f(true);
    float* p = (float*)((Gff4::StructReader*)reader)->ReadFloatVector4ById(&buf, 0x17a0, def);
    unsigned char* n = (unsigned char*)node;
    *(float*)(n + 4) = p[0];
    *(float*)(n + 8) = p[1];
    *(float*)(n + 0xc) = p[2];
    *(float*)(n + 0x10) = p[3];
    return true;
}
}
