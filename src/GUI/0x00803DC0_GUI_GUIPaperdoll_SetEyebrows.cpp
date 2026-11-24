#include "ECBase/ECString.h"
#include <windows.h>


namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// The morph material's part and parameter names are the caller's temporaries (the parameter is built first).
static __forceinline void SetEyebrowWeight(GUI::GUIPaperdoll* doll, const ECBase::ECString& part,
                                           const ECBase::ECString& parameter, float value)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, (unsigned)doll->field_0x28C, value);
}

// FUNCTION: 0x00803DC0
void GUI::GUIPaperdoll::SetEyebrows(float value)
{
    if (field_0x28C >= 0.0f) {
        SetEyebrowWeight(this, L"FaceM1", L"g_vFacialHairWeights", 0.0f);
    }
    field_0x28C = value;
    if (value >= 0.0f) {
        SetEyebrowWeight(this, L"FaceM1", L"g_vFacialHairWeights", 1.0f);
    }
    QueueMorphUpdate();
}
