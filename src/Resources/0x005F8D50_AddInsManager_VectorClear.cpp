#include "AddInsManager.h"

// FUNCTION: 0x005F8D50
template<>
void ECBase::ECDynArray<AddInRecord>::Clear(bool freeStorage)
{
    if (freeStorage) {
        erase(begin(), end());
        std::vector<AddInRecord> tmp;
        tmp.swap(*this);
    } else {
        if (!empty()) {
            resize(0);
        }
    }
}
