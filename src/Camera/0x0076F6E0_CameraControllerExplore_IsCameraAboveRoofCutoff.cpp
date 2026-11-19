#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CameraRig {
public:
    int pad0[0x70 / 4];
    Math::Vector4f finalPosition;
};

class CameraControllerExplore {
public:
    int IsCameraAboveRoofCutoff();
    int unk0;
    CameraRig* rig;
    int pad0[(0x70 - 0x08) / 4];
    Math::Vector4f focus;
    int pad1[(0xA0 - 0x80) / 4];
    float roofCutoffHeight;
};

// FUNCTION: 0x0076F6E0
int CameraControllerExplore::IsCameraAboveRoofCutoff()
{
    __declspec(align(16)) Math::Vector4f diff;
    *(__m128*)&diff = _mm_sub_ps(*(__m128*)&rig->finalPosition, *(__m128*)&focus);
    if (diff.z > roofCutoffHeight) {
        return true;
    } else {
        return false;
    }
}
