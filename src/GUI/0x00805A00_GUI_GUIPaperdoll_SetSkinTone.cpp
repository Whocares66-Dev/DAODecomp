#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int hdr;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    bool empty() const { return size() == 0; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    static int s_default[7];
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    static void* Get();
    char pad0[0x1a0];
    ECBase::ECDynArray<ECBase::ECString> morphs;
};

class SkinToneHolder {
public:
    char pad0[0x10];
    ECBase::ECDynArray<ECBase::ECString> arr;
};

}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00805A00
void GUI::GUIPaperdoll::SetSkinTone(float value)
{
    field_0x2AC = value;
    CharGenMorphConfig* cfg = (CharGenMorphConfig*)CharGenMorphConfig::Get();
    unsigned idx = (unsigned)field_0x2AC;
    ECBase::ECString* src;
    if (idx < cfg->morphs.size())
        src = (ECBase::ECString*)&cfg->morphs.first[idx];
    else
        src = (ECBase::ECString*)&ECBase::ECDynArray<ECBase::ECString>::s_default;

    SkinToneHolder* vec = (SkinToneHolder*)field_0x1E4;
    ECBase::ECDynArray<ECBase::ECString>* arr = &vec->arr;
    ECBase::ECString* dst;
    if (!arr->empty())
        dst = (ECBase::ECString*)&(*arr)[0];
    else
        dst = (ECBase::ECString*)&ECBase::ECDynArray<ECBase::ECString>::s_default;

    ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
    (dst->*copy)(*src);
    QueueMorphUpdate();
}
