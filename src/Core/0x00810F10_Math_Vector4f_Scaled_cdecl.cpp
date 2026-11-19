namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};
}

// FUNCTION: 0x00810F10
void* __cdecl Math::Vector4f::Scaled_cdecl(void* out, float scalar, void* vec) {
    Math::Vector4f* o = (Math::Vector4f*)out;
    Math::Vector4f* v = (Math::Vector4f*)vec;
    o->x = scalar * v->x;
    o->y = v->y * scalar;
    o->z = v->z * scalar;
    o->w = scalar * v->w;
    return out;
}
