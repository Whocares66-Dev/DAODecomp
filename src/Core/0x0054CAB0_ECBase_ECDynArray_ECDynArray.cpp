#include "Animation/ClipContribution.h"
#include "ECBase/ECDynArray.h"


namespace ECBase {
struct DynArrayHeader {
    DynArrayHeader() {}
    ~DynArrayHeader();
};

template<class T> struct DynArrayPointers {
    int pad0;
    T* first;
    T* last;
    T* end;
    DynArrayPointers() {
        first = 0;
        last = 0;
        end = 0;
    }
};

}

// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray
template ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int count);
