#include "ECResMan/TypeList.h"

// FUNCTION: 0x004D0060
unsigned int ECResMan::TypeList::AddUnique(ECBase::ECString *type)
{
    unsigned int index = IndexOf(*type);
    if (index != static_cast<unsigned int>(-1))
    {
        return index;
    }
    unsigned int count = InlineSize();
    push_back(*type);
    return count;
}
