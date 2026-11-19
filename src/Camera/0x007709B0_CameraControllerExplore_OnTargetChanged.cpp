#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CameraControllerExplore {
public:
    void BeginFocusEase(void* target, void* p2);
    void OnTargetChanged(void* target, void* p2);
    int pad0[0x70 / 4];
    Math::Vector4f focus;
    Math::Vector4f targetLastPosition;
    int tacticalViewFlag;
    int pad1[(0x100 - 0x94) / 4];
    Math::Vector4f panOffset;
};

// FUNCTION: 0x007709B0
void CameraControllerExplore::OnTargetChanged(void* target, void* p2)
{
    if (target != 0) {
        if (tacticalViewFlag == 1) {
            *(__m128*)&panOffset = _mm_sub_ps(*(__m128*)&focus, *(__m128*)((char*)target + 0x120));
            panOffset.z = 0.0f;
        }
        else if (p2 != 0) {
            BeginFocusEase(target, p2);
        }
        *(__m128*)&targetLastPosition = *(__m128*)((char*)target + 0x120);
    }
}
