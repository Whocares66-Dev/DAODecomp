#include <windows.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"



extern "C" void __cdecl _invalid_parameter_noinfo();
extern char DAT_00c3955c;

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x280];
    float unk280;
    int unk284;
    float unk288;
    char pad1[0x2c0 - 0x28c];
    struct TattooEntry { ECBase::ECString name; int component; };
    ECBase::ECDynArray<TattooEntry> tattoos;
    void SetMorphMaterialFloat( const ECBase::ECString& part, const ECBase::ECString& parameter, int component, float value);
    void QueueMorphUpdate();
    void SetTattooIntensity(float value);
};
}

// FUNCTION: 0x00803C80
void GUI::GUIPaperdoll::SetTattooIntensity(float value)
{
    unk288 = value;
    float minV = 0.000001f;
    if (!(unk280 < minV)) {
        if (tattoos.size() != 0) {
            {
                int comp = tattoos[(unsigned)unk280].component;
                {
                    SetMorphMaterialFloat(L"FaceM1", L"mml_vTattooParameters", comp, unk288);
                }
                QueueMorphUpdate();
            }
        }
    }
}
