#include "ECResMan/ResourceSource.h"

// FUNCTION: 0x004CEF10
Resource** ECResMan::ResourceMap::Find(ECBase::ECString* const& key)
{
    if (!empty()) {
        iterator it = find(key);
        if (it != end()) {
            return &it->second;
        }
    }
    return &defaultValue;
}
