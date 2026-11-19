namespace Math {
class VectorUA4f {
public:
    float v[4];
    VectorUA4f(const void* src) throw();
    ~VectorUA4f() throw() {}
};

class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* UnitW();
};
}

// FUNCTION: 0x004CC020
void* Math::Vector4f::UnitW() {
    static const float s_components[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static VectorUA4f s_vector2(s_components);
    return &s_vector2;
}
