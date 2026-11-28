#include "ECResMan/TypeList.h"

template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);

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
