#include "Math/SineFade.h"
#include "CameraControllerBase.h"
#include "CameraControllerExplore.h"
#include "Camera/VectorEase.h"

// VectorEase.h declares Math as a class. Bind this local declaration to Math::SineFade::Advance.
#pragma comment(linker, "/alternatename:?Advance@SineFade@@QAEXM@Z=?Advance@SineFade@Math@@QAEXM@Z")



// FUNCTION: 0x0076FB60
void CameraControllerExplore::StepFocusEase(float dt, void* target)
{
    __m128 v = *(__m128*)((char*)target + 0x120);
    *(__m128*)&focusEase.to = v;
    focusEase.Update(dt);
    heightRamp.to = targetHeight;
    heightRamp.Advance(dt);
}
