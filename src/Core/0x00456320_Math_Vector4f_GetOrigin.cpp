#include <stdlib.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f() : x(0), y(0), z(0), w(1) {}
    ~Vector4f();
    static void* GetOrigin();
};
}

// FUNCTION: 0x00456320
void* Math::Vector4f::GetOrigin() {
    static Vector4f s_vector;
    return &s_vector;
}
