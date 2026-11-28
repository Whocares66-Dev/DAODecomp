#include "ECResMan/NameList.h"
#include <algorithm>

// FUNCTION: 0x004E66D0
bool ECResMan::NameList::Contains(const ECBase::ECString &value)
{
    if (empty())
        return false;
    return std::find(begin(), end(), value) != end();
}

// FUNCTION: 0x004E6A60
void ECResMan::NameList::Splice(NameList *other)
{
    splice(end(), *other);
}
