#include "Math/Vector4f.h"
#include "CameraRig.h"
#include "CameraControllerExplore.h"
#include <xmmintrin.h>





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
