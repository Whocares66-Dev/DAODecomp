#include <xmmintrin.h>
namespace Math {
struct __declspec(align(16)) Vector4f { float x,y,z,w; };
}
class CameraRig {
public:
    int pad0[0x70/4];
    Math::Vector4f finalPosition;
    bool IsSphereClear(void* position, bool wide);
};
class CameraControllerExplore {
public:
    bool PanClearsLevel(const Math::Vector4f* pos);
    void* GetFocusOffset(void* out);
    int unk0;
    CameraRig* rig;
    char pad0[0x9d-8];
    unsigned char roomLevel;
    char pad1[0xf0-0x9e];
    Math::Vector4f dragPanOffset;
    Math::Vector4f panOffset;
};
void* CameraControllerExplore::GetFocusOffset(void* out)
{
    *(__m128*)out = _mm_add_ps(*(__m128*)&panOffset, *(__m128*)&dragPanOffset);
    return out;
}
// FUNCTION: 0x0076F420
bool CameraControllerExplore::PanClearsLevel(const Math::Vector4f* pos)
{
    bool result = true;
    if (roomLevel == 0) {
        Math::Vector4f offset;
        Math::Vector4f* focusOffset = (Math::Vector4f*)GetFocusOffset(&offset);
        CameraRig* r = rig;
        Math::Vector4f local;
        *(__m128*)&local = _mm_add_ps(_mm_sub_ps(*(const __m128*)pos, *(__m128*)focusOffset), *(__m128*)&r->finalPosition);
        result = r->IsSphereClear(&local, false);
    }
    return result;
}

