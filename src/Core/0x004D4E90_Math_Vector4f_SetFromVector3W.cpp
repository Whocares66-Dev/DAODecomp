// Candidate for 0x004D4E90 Math::Vector4f::SetFromVector3W. Check: python tools/daocheck.py <this file>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* SetFromVector3W(void* xyz, float w);
};
}

// FUNCTION: 0x004D4E90
void* Math::Vector4f::SetFromVector3W(void* xyz, float w) {
    float* src = (float*)xyz;
    x = src[0];
    y = src[1];
    z = src[2];
    this->w = w;
    return this;
}
