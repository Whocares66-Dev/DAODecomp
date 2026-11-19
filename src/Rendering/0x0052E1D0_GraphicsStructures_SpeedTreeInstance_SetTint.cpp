namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    Vector4f() {}
    Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    __forceinline Vector4f& operator=(const Vector4f& o) {
        if (this != &o) {
            unsigned* d = (unsigned*)this;
            const unsigned* s = (const unsigned*)&o;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
        return *this;
    }
};
}

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x30];
    Math::Vector4f tint;
    Math::Vector4f tintFrond;
    Math::Vector4f tintLeaf;
    void SetTint(const float* tint);
};
}

// FUNCTION: 0x0052E1D0
void GraphicsStructures::SpeedTreeInstance::SetTint(const float* tint)
{
    Math::Vector4f v(tint[0], tint[1], tint[2], tint[3]);
    this->tint = v;
    this->tintFrond = v;
    this->tintLeaf = v;
}
