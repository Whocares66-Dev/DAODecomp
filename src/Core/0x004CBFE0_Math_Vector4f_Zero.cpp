namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src) throw();
    ~VectorUA4f() throw() {}
};

class Vector4f {
public:
    static void* Zero();
};
}

// FUNCTION: 0x004CBFE0
void* Math::Vector4f::Zero() {
    static float s_zeroSource[4];
    static Math::VectorUA4f s_vector(s_zeroSource);
    return &s_vector;
}
