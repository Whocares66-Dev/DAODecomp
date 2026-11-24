#include "ECResMan/ResourceSource.h"

// FUNCTION: 0x004CEF80
void ECResMan::ResourceMap::Remove(ECBase::ECString* const& key)
{
    if (!empty()) {
        iterator it = find(key);
        if (it != end()) {
            Resource* p = it->second;
            erase(it);
            if (p) {
                p->~Resource();
                ::operator delete(p);
            }
        }
    }
}
