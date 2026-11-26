#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();

template<class T> inline T* GetTexture(std::vector<T>& values, unsigned i, T* dflt)
{
    return i < values.size() ? &values[i] : dflt;
}
namespace GUI { namespace HeadPreset { struct Texture; } }
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }

namespace GUI {
namespace HeadPreset {
struct Texture {
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
};
}

class PaperdollData {
public:
    char pad0[0x50];
    std::vector<HeadPreset::Texture> tex;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphTexture(ECBase::ECString* part, ECBase::ECString* parameter);
};
}

// FUNCTION: 0x007FF680
int GUI::GUIPaperdoll::FindMorphTexture(ECBase::ECString* part, ECBase::ECString* parameter)
{
    for (unsigned i = 0; i < field_0x1E4->tex.size(); ++i) {
        if (GetTexture(field_0x1E4->tex, i, &ECBase::ECDynArray<HeadPreset::Texture>::s_default)->a.EqualsNoCase(part)
            && GetTexture(field_0x1E4->tex, i, &ECBase::ECDynArray<HeadPreset::Texture>::s_default)->b.EqualsNoCase(parameter))
            return i;
    }
    return -1;
}
