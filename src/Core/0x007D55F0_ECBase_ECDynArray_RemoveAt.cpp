#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

namespace EC {
namespace Cutscene {
namespace Actor {

}
}
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline void CheckIter(T* p) {
        if (p > last || p < first) _invalid_parameter_noinfo();
    }
    void RemoveAt(unsigned int index);
    void FUN_007D4B80(void* out, void* self, void* begin, void* self2, void* end);
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x007D55F0
void ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::RemoveAt(unsigned int index)
{
    typedef EC::Cutscene::Actor::ClipRecord T;
    void* loc[4];
    T* begin = first;
    if (begin != 0 && index < size()) {
        if (begin > last) _invalid_parameter_noinfo();
        loc[1] = begin;
        T* p = begin + index;
        CheckIter(p);
        T* e = p + 1;
        loc[0] = this;
        loc[1] = p;
        CheckIter(e);
        begin = first;
        if (begin > last) _invalid_parameter_noinfo();
        T* r = begin + index;
        loc[3] = begin;
        CheckIter(r);
        FUN_007D4B80(&loc[2], this, r, loc[0], e);
    }
}
