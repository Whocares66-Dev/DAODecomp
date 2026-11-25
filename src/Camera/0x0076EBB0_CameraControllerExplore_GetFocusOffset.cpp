#include "CameraControllerExplore.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>



// FUNCTION: 0x0076EBB0
void* CameraControllerExplore::GetFocusOffset(void* out)
{
    *(__m128*)out = _mm_add_ps(*(__m128*)&panOffset, *(__m128*)&dragPanOffset);
    return out;
}
