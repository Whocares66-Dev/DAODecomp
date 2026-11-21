#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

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

// FUNCTION: 0x00803F60
void GUI::GUIPaperdoll::SetStubble(float value)
{
    field_0x290 = value;
    unsigned int bits = (unsigned int)value;
    for (unsigned int i = 0; i < 4; ++i) {
        if (bits & (1 << i)) {
            std::wstring weights(L"g_vFacialHairWeights");
            std::wstring part(L"FaceM1");
            SetMorphMaterialFloat(&part, &weights, i + 4, 1.0f);
        } else {
            std::wstring weights(L"g_vFacialHairWeights");
            std::wstring part(L"FaceM1");
            SetMorphMaterialFloat(&part, &weights, i + 4, 0.0f);
        }
    }
    QueueMorphUpdate();
}

