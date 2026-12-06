#include "PCH/CorePCH.h"
#include "WStringMap.h"

typedef WStringMap<ECBase::ECString *> OwnedStringMap;

// FUNCTION: 0x005C3FC0
template <> void OwnedStringMap::ClearAndDeleteValues()
{
    for (Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}
