#include "Math/Vector4f.h"
#include <xmmintrin.h>


class CameraControllerExplore {
public:
    void* GetFocusOffset(void* out);
    int pad0[0xF0 / 4];
    Math::Vector4f dragPanOffset;
    Math::Vector4f panOffset;
};

// FUNCTION: 0x0076EBB0
void* CameraControllerExplore::GetFocusOffset(void* out)
{
    *(__m128*)out = _mm_add_ps(*(__m128*)&panOffset, *(__m128*)&dragPanOffset);
    return out;
}
