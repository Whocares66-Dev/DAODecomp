#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();

template<class T> inline T* GetVectorElement(std::vector<T>& values, unsigned i, T* dflt) {
    return i < values.size() ? &values[i] : dflt;
}

extern char DAT_00C31D38;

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
        if (GetVectorElement(field_0x1E4->params, i, (HeadPreset::MaterialParam*)&DAT_00C31D38)->material.EqualsNoCase(material)
            && GetVectorElement(field_0x1E4->params, i, (HeadPreset::MaterialParam*)&DAT_00C31D38)->parameter.EqualsNoCase(parameter)
            && GetVectorElement(field_0x1E4->params, i, (HeadPreset::MaterialParam*)&DAT_00C31D38)->index == index)
            return i;
    }
    return -1;
}
