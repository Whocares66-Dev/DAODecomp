#include <vector>

#include "ECBase/ECDynArray.h"


// FUNCTION: 0x0086B9A0
void ECBase::ECDynArray<unsigned int>::Clear(bool freeMemory)
{
    if (freeMemory) {
        clear();
        std::vector<unsigned int>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}
