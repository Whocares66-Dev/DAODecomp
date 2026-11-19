// Candidate for 0x0095BA40 Math::VectorUA4f::VectorUA4f. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f();
};
}

// FUNCTION: 0x0095BA40
Math::VectorUA4f::VectorUA4f()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 0.0f;
}
