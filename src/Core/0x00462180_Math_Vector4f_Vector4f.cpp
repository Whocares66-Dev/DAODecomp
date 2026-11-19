// Candidate for 0x00462180 Math::Vector4f::Vector4f. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f();
};
}

// FUNCTION: 0x00462180
Math::Vector4f::Vector4f() {
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 1.0f;
}
