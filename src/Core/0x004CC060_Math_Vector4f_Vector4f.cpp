namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f(bool unitW);
    static void* Zero();
    static void* UnitW();
};
}

// FUNCTION: 0x004CC060
Math::Vector4f::Vector4f(bool unitW) {
    float* p;
    if (unitW) {
        p = (float*)UnitW();
    } else {
        p = (float*)Zero();
    }
    x = p[0];
    y = p[1];
    z = p[2];
    w = p[3];
}
