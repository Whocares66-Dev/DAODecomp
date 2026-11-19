#include <string.h>

namespace Math {
class Matrix4x4f {
public:
    static void* GetIdentity(void);
    float v[16];
};
}

struct IdentityInit {
    IdentityInit() {}
};

// FUNCTION: 0x004D38E0
void* Math::Matrix4x4f::GetIdentity(void)
{
    static IdentityInit s_init;
    static bool s_built;
    static float s_identity[16];
    if (!s_built) {
        memset(s_identity, 0, 0x40);
        s_identity[0] = 1.0f;
        s_identity[5] = 1.0f;
        s_identity[10] = 1.0f;
        s_identity[15] = 1.0f;
        s_built = true;
    }
    return s_identity;
}
