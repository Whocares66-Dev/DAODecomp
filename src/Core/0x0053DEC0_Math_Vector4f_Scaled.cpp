namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void Scaled(void* out, float s);
};
}

// FUNCTION: 0x0053DEC0
void Math::Vector4f::Scaled(void* out, float s) {
    float* o = (float*)out;
    o[0] = s * x;
    o[1] = y * s;
    o[2] = z * s;
    o[3] = s * w;
}
