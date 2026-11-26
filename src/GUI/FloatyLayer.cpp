#include "FloatyLayer.h"
#include "dao_vc8_intrin.h"
#include "GUI/FloatyPool.h"
#include "Floaty.h"

namespace Math {
float __stdcall Lerp(float a, float b, float t);
}

namespace Math {
float __stdcall InverseLerp(float a, float b, float c);
}


// From src/GUI/0x00523880_FloatyLayer_Get.cpp
// FUNCTION: 0x00523880
FloatyLayer* FloatyLayer::Get()
{
    static FloatyLayer* s_instance;
    if (s_instance == 0) {
        FloatyLayer* p = new FloatyLayer();
        s_instance = p;
    }
    return s_instance;
}

// From src/GUI/0x0063BFA0_GUI_GUIFloatyLayer_CalcDistanceScale.cpp
// FUNCTION: 0x0063BFA0
float FloatyLayer::CalcDistanceScale(float distance)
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

// From src/GUI/0x0063C020_GUI_GUIFloatyLayer_CalcNearScale.cpp
// FUNCTION: 0x0063C020
float FloatyLayer::CalcNearScale(float distance)
{
    static float s_valueNear = 1.0f;
    static float s_depthNear = 5.0f;
    static float s_valueFar = 0.6666667f;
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
    return Math::Lerp(d, s_valueNear, s_valueFar);
}

// From src/GUI/0x0063CDE0_GUI_GUIFloatyLayer_ReleaseFloaty.cpp
// FUNCTION: 0x0063CDE0
void FloatyLayer::ReleaseFloaty(void* floatyRef)
{
    Floaty* f = *(Floaty**)floatyRef;
    if (f != 0) {
        f->QueueDestroy();
        (*(Floaty**)floatyRef)->Init(false, 0, 0);
        Floaty* g = *(Floaty**)floatyRef;
        int kind = g->unk28;
        g->unk28 = 0;
        (*(Floaty**)floatyRef)->unk20 = 1;
        switch (kind) {
        case 1:
            s_statsFloatyPool.Release(floatyRef);
            return;
        case 2:
            s_messageFloatyPool.Release(floatyRef);
            return;
        case 3:
            s_iconFloatyPool.Release(floatyRef);
            return;
        case 4:
            s_actionBarFloatyPool.Release(floatyRef);
            return;
        case 5:
            s_offscreenIndicatorFloatyPool.Release(floatyRef);
            return;
        case 6:
            s_debugWorldSpaceTextFloatyPool.Release(floatyRef);
            return;
        }
    }
}
