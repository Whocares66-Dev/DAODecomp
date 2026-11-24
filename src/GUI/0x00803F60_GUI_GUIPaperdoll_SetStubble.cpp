#include "ECBase/ECString.h"
#include <windows.h>


namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x290];
    float field_0x290;
    void SetStubble(float value);
    void SetMorphMaterialFloat(void* part, void* parameter, int component, float value);
    void QueueMorphUpdate();
};
}

// The morph material's part and parameter names are the caller's temporaries (the parameter is built first).
static __forceinline void SetMaterialFloat(GUI::GUIPaperdoll* doll, const ECBase::ECString& part,
                                           const ECBase::ECString& parameter, int component, float value)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, component, value);
}

// FUNCTION: 0x00803F60
void GUI::GUIPaperdoll::SetStubble(float value)
{
    field_0x290 = value;
    unsigned int bits = (unsigned int)value;
    for (unsigned int i = 0; i < 4; ++i) {
        if (bits & (1 << i)) {
            SetMaterialFloat(this, L"FaceM1", L"g_vFacialHairWeights", i + 4, 1.0f);
        } else {
            SetMaterialFloat(this, L"FaceM1", L"g_vFacialHairWeights", i + 4, 0.0f);
        }
    }
    QueueMorphUpdate();
}

