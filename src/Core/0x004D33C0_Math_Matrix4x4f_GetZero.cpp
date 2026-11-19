// Candidate for 0x004D33C0 Math::Matrix4x4f::GetZero.

namespace Math {
class Matrix4x4f {
public:
    Matrix4x4f& operator=(const float* src);
    static void* GetZero(void);
    float v[16];
};
}

extern const float DAT_00af0df8[16];

// FUNCTION: 0x004D33C0
void* Math::Matrix4x4f::GetZero(void)
{
    static Matrix4x4f s_zero;
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_zero = DAT_00af0df8;
    }
    return &s_zero;
}
