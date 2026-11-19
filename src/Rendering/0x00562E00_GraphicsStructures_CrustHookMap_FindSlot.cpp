// Candidate for 0x00562E00 GraphicsStructures::CrustHookMap::FindSlot. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
template<class K, class V> V __stdcall MapFindValue(const K& key);
}

namespace GraphicsStructures {
class CrustHookMap {
public:
    void** FindSlot(unsigned int hookId);
};
}

// FUNCTION: 0x00562E00
void** GraphicsStructures::CrustHookMap::FindSlot(unsigned int hookId)
{
    return (void**)Core::MapFindValue<unsigned int, void*>(hookId);
}
