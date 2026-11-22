#include "AddInItem.h"  // verified class header (tools/adopt.py)


namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00479930
unsigned int ECBase::ECDynArray<AddInItem>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return (unk8 - unk4) / 0x1d0;
}
