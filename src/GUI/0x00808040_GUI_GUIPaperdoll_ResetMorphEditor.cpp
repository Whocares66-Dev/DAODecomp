#include <windows.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n);
    int pad[4];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Math {

}

namespace GUI {
class HeadPreset {
public:
    HeadPreset();
    ~HeadPreset();
    std::vector<std::wstring> a;
    std::vector<std::wstring> b;
    char pad[0x60 - 0x20];
};

class GUIPaperdoll {
public:
    void SetTattooColor(float value);
    void SetMorphTargetWeight(std::wstring* name, float weight, bool add);
    void SetMorphMaterialVector(std::wstring* part, std::wstring* parameter, int component, const Math::VectorUA4f& vector4);
    void SetMorphMaterialFloat(std::wstring* part, std::wstring* parameter, int component, float value);
    void ResetMorphEditor();
    char pad0[0xd8];
    unsigned char flagD8;
    char pad1[0x1e4 - 0xd9];
    HeadPreset* field1E4;
    char pad2[0x21c - 0x1e8];
    float f21C;
    char pad3[0x288 - 0x220];
    float f288;
    float f28C;
    char pad4[0x294 - 0x290];
    float f294;
    char pad5[0x2b4 - 0x298];
    float f2B4;
    char pad6[0x2bc - 0x2b8];
    float f2BC;
};
}

// FUNCTION: 0x00808040
void GUI::GUIPaperdoll::ResetMorphEditor()
{
    if (field1E4) {
        delete field1E4;
    }
    field1E4 = new HeadPreset();
    field1E4->a.resize(6);
    field1E4->b.resize(12);
    memset((char*)this + 0x1f8, 0, 200);
    f21C = 1.0f;
    f2B4 = 1.0f;
    f2BC = 1.0f;
    f288 = 1.0f;
    flagD8 = 1;
    f28C = -1.0f;
    f294 = -1.0f;
    SetTattooColor(0.0f);
    flagD8 = 0;
    {
        std::wstring a(L"UH_UEM_BASa_0");
        SetMorphTargetWeight(&a, 0.0f, true);
    }
    {
        std::wstring a(L"UH_ULM_BASa_0");
        SetMorphTargetWeight(&a, 0.0f, true);
    }
    {
        std::wstring a(L"UH_UHM_BASa_0");
        SetMorphTargetWeight(&a, 0.0f, true);
    }
    {
        std::wstring mml(L"mml_vTattooParameters");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialVector(&faceM1, &mml, 1, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        std::wstring mml(L"mml_vTattooParameters");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialVector(&faceM1, &mml, 2, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        std::wstring mml(L"mml_vTattooParameters");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialVector(&faceM1, &mml, 3, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        std::wstring mml(L"mml_vTattooParameters");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialVector(&faceM1, &mml, 4, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        std::wstring hair(L"g_vFacialHairColour");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialVector(&faceM1, &hair, 0, Math::VectorUA4f(0.08f, 0.04f, 0.05f, 1.0f));
    }
    {
        std::wstring weights(L"g_vFacialHairWeights");
        std::wstring faceM1(L"FaceM1");
        SetMorphMaterialFloat(&faceM1, &weights, 4, 0.0f);
    }
}
