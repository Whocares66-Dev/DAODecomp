#include "ECBase/ECDynArray.h"

struct Record2C {
    unsigned char bytes[0x2C];
    ~Record2C();
    Record2C& operator=(const Record2C&);
};

// FUNCTION: 0x005F1F10 ECBase::ECDynArray<Record2C>::RemoveAt
template<>
void ECBase::ECDynArray<Record2C>::RemoveAt(unsigned int index)
{
    if (index < size()) {
        erase(begin() + index, begin() + index + 1);
    }
}
