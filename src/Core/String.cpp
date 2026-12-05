#include "PCH/CorePCH.h"
#include <ctype.h>
#include "String/String.h"

// FUNCTION: 0x00851E00
int __cdecl String::EqualsNoCase(const ECBase::PoolString *a, const ECBase::PoolString *b)
{
    if (a->size() != b->size())
        return -1;
    ECBase::PoolString::const_iterator i = a->begin();
    ECBase::PoolString::const_iterator j = b->begin();
    if (a->size() != b->size())
        return -1;
    while (i != a->end())
    {
        if (j == b->end())
            return 0;
        if (toupper(*i) != toupper(*j))
            return -1;
        ++i;
        ++j;
    }
    return 0;
}
