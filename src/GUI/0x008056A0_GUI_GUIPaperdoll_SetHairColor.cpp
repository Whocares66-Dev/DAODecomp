#pragma auto_inline(off)
#pragma inline_depth(0)

#include <stddef.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)


namespace ECBase {
template<class T>
class ECDynArray {
public:
    __forceinline unsigned size() const {
        return first ? last - first : 0;
    }

    __forceinline T& operator[](unsigned index) {
        if (index < size())
            return static_cast<T* volatile&>(first)[index];
        return s_default;
    }

    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

namespace GUI {
typedef ECBase::ECDynArray<ECBase::ECString> ColorArray;

struct PaperdollData {
    char pad0[0x10];
    ColorArray strings;
};

class CharGenMorphConfig {
public:
    static CharGenMorphConfig* Get();
    char pad0[0x190];
    ColorArray hair;
    char pad1A0[0x200 - 0x1A0];
    ColorArray beard;
};

class GUIPaperdoll {
public:
    void SetHairColor(float value);
    void QueueMorphUpdate();
    char pad0[0x1E4];
    PaperdollData* field_0x1E4;
    char pad1E8[0x2A4 - 0x1E8];
    float unk2A4;
};
}


// FUNCTION: 0x008056A0
void GUI::GUIPaperdoll::SetHairColor(float value)
{
    typedef ECBase::ECString& (ECBase::ECString::*Assign)(const ECBase::ECString&);
    Assign assign = &ECBase::ECString::operator=;
    unk2A4 = value;
    unsigned index = static_cast<unsigned>(value);

    char* __restrict palette = reinterpret_cast<char*>(CharGenMorphConfig::Get());
    palette += offsetof(CharGenMorphConfig, hair);
    (static_cast<ECBase::ECString&>(field_0x1E4->strings[3]).*assign)(static_cast<const ECBase::ECString&>((*reinterpret_cast<ColorArray*>(palette))[index]));
    (static_cast<ECBase::ECString&>(field_0x1E4->strings[11]).*assign)(static_cast<const ECBase::ECString&>(CharGenMorphConfig::Get()->beard[index]));
    QueueMorphUpdate();
}
