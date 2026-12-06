#include "PCH/CorePCH.h"
#include "Map.h"
#include "RefHandle.h"

typedef Map<unsigned int, RefHandle> HandleMap;

template <> HandleMap::Iterator HandleMap::Find(const unsigned int &key);

// FUNCTION: 0x004FF0E0
template <> HandleMap::Iterator HandleMap::Find(const unsigned int &key)
{
    Iterator result;
    Tree::iterator found = entries.find(key);
    if (found != entries.end())
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}
