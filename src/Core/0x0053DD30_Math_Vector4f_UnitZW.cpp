namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* UnitZW();
};
}

// FUNCTION: 0x0053DD30
void* Math::Vector4f::UnitZW() {
    static int s_guard;
    static Math::Vector4f s_vector;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 0;
        s_vector.y = 0;
        s_vector.z = 1.0f;
        s_vector.w = 0;
    }
    return &s_vector;
}
