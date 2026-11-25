#include "CameraControllerExplore.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>



// FUNCTION: 0x007709B0
void CameraControllerExplore::OnTargetChanged(void* target, void* p2)
{
    if (target != 0) {
        if (tacticalViewFlag == 1) {
            *(__m128*)&panOffset = _mm_sub_ps(*(__m128*)&focus, *(__m128*)((char*)target + 0x120));
            panOffset.z = 0.0f;
        }
        else if (p2 != 0) {
            BeginFocusEase((CCObject *)(target), (CCObject *)(p2));
        }
        *(__m128*)&targetLastPosition = *(__m128*)((char*)target + 0x120);
    }
}
