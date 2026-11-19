namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* UnitW();
};
}

// FUNCTION: 0x00461FD0
void* Math::Vector4f::UnitW() {
    static unsigned int s_guard;
    static Math::Vector4f s_vector;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 0;
        s_vector.y = 0;
        s_vector.z = 0;
        s_vector.w = 1;
    }
    return &s_vector;
}
