namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(float x, float y, float z, float w) throw();
};

class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* Zero();
};
}

// FUNCTION: 0x004D4E50
void* Math::Vector4f::Zero()
{
    static Math::VectorUA4f s_vector2(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_vector2;
}
