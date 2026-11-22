#include "Camera/VectorEase.h"

// VectorEase.h declares Math as a class. Bind this local declaration to Math::SineFade::Advance.
class SineFade {
public:
    void Advance(float dt);
    int pad0;
    float target;
    int pad1[(0x20 - 0x08) / 4];
};
#pragma comment(linker, "/alternatename:?Advance@SineFade@@QAEXM@Z=?Advance@SineFade@Math@@QAEXM@Z")

class CameraControllerBase {
public:
    int pad0[0x2C / 4];
    float targetHeight;
};

class CameraControllerExplore : public CameraControllerBase {
public:
    int pad1[(0x120 - 0x30) / 4];
    Math::Vector4f flatRight;
    Camera::VectorEase focusEase;
    SineFade heightRamp;
    void StepFocusEase(float dt, void* target);
};

// FUNCTION: 0x0076FB60
void CameraControllerExplore::StepFocusEase(float dt, void* target)
{
    __m128 v = *(__m128*)((char*)target + 0x120);
    *(__m128*)&focusEase.to = v;
    focusEase.Update(dt);
    heightRamp.target = targetHeight;
    heightRamp.Advance(dt);
}
