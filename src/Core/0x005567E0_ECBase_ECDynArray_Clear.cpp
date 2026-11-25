#include <vector>

#include "ECBase/ECDynArray.h"


// FUNCTION: 0x005567E0
void ECBase::ECDynArray<float>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<float>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
