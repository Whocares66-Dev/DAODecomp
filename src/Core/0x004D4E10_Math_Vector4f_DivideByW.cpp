namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* DivideByW();
};
}

// FUNCTION: 0x004D4E10
void* Math::Vector4f::DivideByW() {
    if (w != 0.0f) {
        float r = 1.0f / w;
        x = r * x;
        y = y * r;
        z = r * z;
        w = 1.0f;
    }
    return this;
}
