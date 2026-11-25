#include <vector>

#include "ECBase/ECDynArray.h"


// FUNCTION: 0x00634F20
void ECBase::ECDynArray<unsigned int>::Clear(bool freeMemory)
{
    if (freeMemory) {
        clear();
        std::vector<unsigned int>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}
