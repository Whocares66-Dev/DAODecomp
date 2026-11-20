#include <intrin.h>
namespace Math {
float __stdcall Lerp(float a, float b, float t);
float __stdcall InverseLerp(float a, float b, float c);
}

namespace GUI {
class GUIFloatyLayer {
public:
    static float __stdcall CalcDistanceScale(float distance);
};

// FUNCTION: 0x0063BFA0
float __stdcall GUIFloatyLayer::CalcDistanceScale(float distance)
{
    static float s_scaleNear = 1.0f;
    static float s_depthNear = 5.0f;
    static float s_scaleFar = 0.6666667f;
    static float s_depthFar = 30.0f;
    float d = Math::InverseLerp(distance, s_depthNear, s_depthFar);
    if (d > 0.0f) {
        if (d < 1.0f) {
            _ReadWriteBarrier();
        } else {
            d = 1.0f;
        }
    } else {
        d = 0.0f;
    }
    return Math::Lerp(d, s_scaleNear, s_scaleFar);
}
}
