#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803DC0
void GUI::GUIPaperdoll::SetEyebrows(float value)
{
    if (field_0x28C >= 0.0f) {
        std::wstring weights(L"g_vFacialHairWeights");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialFloat(&faceM1, &weights, (unsigned)field_0x28C, 0.0f);
    }
    field_0x28C = value;
    if (value >= 0.0f) {
        std::wstring weights(L"g_vFacialHairWeights");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialFloat(&faceM1, &weights, (unsigned)field_0x28C, 1.0f);
    }
    QueueMorphUpdate();
}
