#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace GUI {
namespace HeadPreset {
struct ModelWeight {
    char pad[12];
};
}
}

namespace ECBase {


template<class T> class ECDynArray {
public:
    char pad0[0x24];
    T* volatile first;
    T* volatile last;
    unsigned Size() {
        T* f = first;
        return f == 0 ? 0 : (unsigned)(last - f);
    }
    T* At(unsigned i) {
        if (i < Size()) {
            return first + i;
        }
        return &s_default;
    }
    static T s_default;
};
}

class Stub {
public:
    void* GetDword_0x0();
};

namespace GUI {
// keeps its own GUIPaperdoll: C2440 'initializing' : cannot convert from 'char *' to 'ECBase::ECDynArray<T> *'
class GUIPaperdoll {
public:
    char pad0[0x1e4];
    ECBase::ECDynArray<HeadPreset::ModelWeight>* field_0x1E4;
    int FindMorphTarget(void* name);
};
}

// FUNCTION: 0x007FF570
int GUI::GUIPaperdoll::FindMorphTarget(void* name)
{
    unsigned i = 0;
    bool found = false;
    for (;;) {
        ECBase::ECDynArray<HeadPreset::ModelWeight>* a = field_0x1E4;
        if (!(i < a->Size())) {
            break;
        }
        Stub* s = (Stub*)a->At(i);
        ECBase::ECString* str = (ECBase::ECString*)((char*)s->GetDword_0x0() + 8);
        if (str->EqualsNoCase((ECBase::ECString*)name)) {
            found = true;
            break;
        }
        ++i;
    }
    if (found) {
        return (int)i;
    }
    return -1;
}
