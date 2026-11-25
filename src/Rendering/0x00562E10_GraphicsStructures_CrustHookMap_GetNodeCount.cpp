namespace Core {
template<class K, class V> V __stdcall MapFindValue(const K& key);
}

#include <vector>
#include "GraphicsStructures/CrustHookMap.h"




// FUNCTION: 0x00562E10
unsigned int GraphicsStructures::CrustHookMap::GetNodeCount(unsigned int hookId)
{
    unsigned int count = 0;
    std::vector<void*>* nodes = *(std::vector<void*>**)Core::MapFindValue<unsigned int, void*>(hookId);
    if (nodes != 0)
        count = nodes->size();
    return count;
}
