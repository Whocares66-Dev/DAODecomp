#include <vector>
#include "Elem16.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    int unk4;
    int unk8;
    void ReserveIfAboveSize(unsigned int n);
};
}

// FUNCTION: 0x0087EA20
void ECBase::ECDynArray<unsigned char>::ReserveIfAboveSize(unsigned int n)
{
    int count;
    if (unk4 == 0) {
        count = 0;
    } else {
        count = (unk8 - unk4) >> 4;
    }
    if (n > (unsigned int)count) {
        ((std::vector<Elem16>*)this)->reserve(n);
    }
}
