#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


namespace Multithreading {

}

class Core {
public:
    template<class T> int VectorIndexOf(T* name);
    template<class T> T* VectorAtOrEmpty(int index);
};

class AnimBase {
public:
    char pad0[0x64];
    Core treeNames;
    char pad1[0xF4 - 0x65];
    int mutex[8];

    void SwapTreesIfOutOfOrder(ECBase::ECString* param_1, ECBase::ECString* param_2);
};

// FUNCTION: 0x00A5E090
void AnimBase::SwapTreesIfOutOfOrder(ECBase::ECString* param_1, ECBase::ECString* param_2)
{
    Multithreading::ScopedLock lock(mutex, true);
    int index = treeNames.VectorIndexOf(param_1);
    int index2 = treeNames.VectorIndexOf(param_2);
    if (index >= 0 && index2 >= 0 && index > index2) {
        *treeNames.VectorAtOrEmpty<ECBase::ECString>(index2) = *param_1;
        *treeNames.VectorAtOrEmpty<ECBase::ECString>(index) = *param_2;
    }
}
