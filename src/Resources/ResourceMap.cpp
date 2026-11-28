#include "ECResMan/ResourceSource.h"

template <>
ECResMan::ResourceMap::Cursor ECResMan::ResourceMap::Base::insert(const ECResMan::ResourceMap::Base::value_type &);

// From src/Resources/0x004CEF10_ECResMan_ResourceMap_Find.cpp
// FUNCTION: 0x004CEF10
Resource **ECResMan::ResourceMap::Find(ECBase::ECString *const &key)
{
    if (!empty())
    {
        iterator it = find(key);
        if (it != end())
        {
            return &it->second;
        }
    }
    return &defaultValue;
}

// From src/Resources/0x004CEF80_ECResMan_ResourceMap_Remove.cpp
// FUNCTION: 0x004CEF80
void ECResMan::ResourceMap::Remove(ECBase::ECString *const &key)
{
    if (!empty())
    {
        iterator it = find(key);
        if (it != end())
        {
            Resource *p = it->second;
            erase(it);
            if (p)
            {
                p->~Resource();
                ::operator delete(p);
            }
        }
    }
}

// FUNCTION: 0x004D0030
bool ECResMan::ResourceMap::Add(ECBase::ECString *const &key, Resource *const &value)
{
    Base::value_type entry(key, value);
    return insert(entry).second;
}
