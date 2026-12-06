#include "PCH/CorePCH.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"

typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;

template <> void TeamMap::MapEraseDeleteVector(const int &key);

// FUNCTION: 0x00680DE0
template <> void TeamMap::MapEraseDeleteVector(const int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    if (found != entries.end())
    {
        delete found->second;
        entries.erase(found);
    }
}
