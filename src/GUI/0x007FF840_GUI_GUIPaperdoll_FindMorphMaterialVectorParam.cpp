#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
template<class T>
__forceinline T* GetVectorElement(std::vector<T>& values, unsigned i, T* dflt)
{
    return i < values.size() ? &values[i] : dflt;
}

namespace GUI { namespace HeadPreset { struct MaterialVectorParam; } }
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }

namespace GUI {
namespace HeadPreset {
struct MaterialVectorParam {
    ECBase::ECString material;
    ECBase::ECString parameter;
    int index;
    int unk3C; int unk40; int unk44; int unk48;
};
}

class PaperdollData {
public:
    char pad0[0x40];
    std::vector<HeadPreset::MaterialVectorParam> params;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphMaterialVectorParam(ECBase::ECString* material, ECBase::ECString* parameter, int index);
};
}

// FUNCTION: 0x007FF840
int GUI::GUIPaperdoll::FindMorphMaterialVectorParam(ECBase::ECString* material, ECBase::ECString* parameter, int index)
{
    for (unsigned i = 0; i < field_0x1E4->params.size(); ++i) {
        if (GetVectorElement(field_0x1E4->params, i, &ECBase::ECDynArray<HeadPreset::MaterialVectorParam>::s_default)->material.EqualsNoCase(material)
            && GetVectorElement(field_0x1E4->params, i, &ECBase::ECDynArray<HeadPreset::MaterialVectorParam>::s_default)->parameter.EqualsNoCase(parameter)
            && GetVectorElement(field_0x1E4->params, i, &ECBase::ECDynArray<HeadPreset::MaterialVectorParam>::s_default)->index == index)
            return i;
    }
    return -1;
}
