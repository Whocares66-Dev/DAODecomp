#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    static void* Zero();
};

class ZeroVector : public VectorUA4f {
public:
    ZeroVector(const void* src) throw() : VectorUA4f(src) {}
    ~ZeroVector() throw() {}
};
}

// FUNCTION: 0x004CBFE0
void* Math::Vector4f::Zero() {
    static float s_zeroSource[4];
    static Math::ZeroVector s_vector(s_zeroSource);
    return &s_vector;
}
