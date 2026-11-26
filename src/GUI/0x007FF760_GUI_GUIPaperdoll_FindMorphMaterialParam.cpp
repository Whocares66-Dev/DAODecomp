#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();

template<class T> inline T* GetVectorElement(std::vector<T>& values, unsigned i, T* dflt) {
    return i < values.size() ? &values[i] : dflt;
}

namespace GUI { namespace HeadPreset { struct MaterialParam; } }
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }

namespace GUI {
namespace HeadPreset {
struct MaterialParam {
    ECBase::ECString material;
    ECBase::ECString parameter;
    int index;
    int unk3C;
};
}

class PaperdollData {
public:
    char pad0[0x30];
    std::vector<HeadPreset::MaterialParam> params;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphMaterialParam(ECBase::ECString* material, ECBase::ECString* parameter, int index);
};
}

// FUNCTION: 0x007FF760
int GUI::GUIPaperdoll::FindMorphMaterialParam(ECBase::ECString* material, ECBase::ECString* parameter, int index)
{
    for (unsigned i = 0; i < field_0x1E4->params.size(); ++i) {
        if (GetVectorElement(field_0x1E4->params, i, &ECBase::ECDynArray<HeadPreset::MaterialParam>::s_default)->material.EqualsNoCase(material)
            && GetVectorElement(field_0x1E4->params, i, &ECBase::ECDynArray<HeadPreset::MaterialParam>::s_default)->parameter.EqualsNoCase(parameter)
            && GetVectorElement(field_0x1E4->params, i, &ECBase::ECDynArray<HeadPreset::MaterialParam>::s_default)->index == index)
            return i;
    }
    return -1;
}
