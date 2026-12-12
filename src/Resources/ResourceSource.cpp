// The original translation unit of the object 0x004E6550..0x004E6EE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECBase/AssignCursor.h"
#include "ECResMan/ResourceSource.h"
#include "ECResMan/NameList.h"
#include "ECResMan/ResMan.h"
#include <algorithm>

template __declspec(noinline) void std::list<ECBase::ECString>::push_back(const ECBase::ECString &);

// FUNCTION: 0x004E6550
bool ECResMan::ResourceSource::ReplaceBufferIfValid(Resource *resource, unsigned int a, unsigned int b,
                                                    unsigned char *c)
{
    if (resource != 0)
    {
        return resource->ReplaceBuffer(a, b, c);
    }
    return false;
}

// From src/Resources/0x004E6580_ECResMan_ResourceSource_Lock.cpp
// FUNCTION: 0x004E6580
bool ECResMan::ResourceSource::Lock(bool block)
{
    return mutex.Lock(block ? 0 : -1) != 0;
}

// From src/Resources/0x004E65A0_ECResMan_ResourceSource_Unlock.cpp
// FUNCTION: 0x004E65A0
bool ECResMan::ResourceSource::Unlock()
{
    return mutex.Unlock() != 0;
}

// From src/Resources/0x004E65B0_ECResMan_ResourceSource_AddReference.cpp
// FUNCTION: 0x004E65B0
void ECResMan::ResourceSource::AddReference()
{
    if (Lock(false))
    {
        ++refCount;
        Unlock();
    }
}

// From src/Resources/0x004E65D0_ECResMan_ResourceSource_RemoveReference.cpp
// FUNCTION: 0x004E65D0
void ECResMan::ResourceSource::RemoveReference()
{
    if (Lock(false))
    {
        if (refCount > 0)
        {
            --refCount;
        }
        Unlock();
    }
}

// From src/Resources/0x004E6600_ECResMan_ResourceSource_GetReferenceCount.cpp
// FUNCTION: 0x004E6600
int ECResMan::ResourceSource::GetReferenceCount()
{
    int count = 0;
    if (Lock(false))
    {
        count = refCount;
        Unlock();
    }
    return count;
}

// FUNCTION: 0x004E6620 std::_Find<std::list<ECBase::ECString>::_Iterator<0>, ECBase::ECString>

// From src/Resources/0x004E6660_ECResMan_ResourceSource_ComesBefore.cpp
// NOTE: Inverted DAOAddressLibrary name — semantically "SortsAfter": true when
// this source sorts after `other` (higher priority number, higher sort rank, or
// lexicographically smaller name).
// FUNCTION: 0x004E6660
bool ECResMan::ResourceSource::ComesBefore(ResourceSource *other)
{
    unsigned int otherPriority = other->priority;
    return (priority > otherPriority) || (priority == other->priority && GetSortRank() > other->GetSortRank()) ||
           (priority == other->priority && GetSortRank() == other->GetSortRank() && name < other->name);
}

// FUNCTION: 0x004E66D0
bool ECResMan::NameList::Contains(const ECBase::ECString &value)
{
    if (empty())
        return false;
    return std::find(begin(), end(), value) != end();
}

// From src/Resources/0x004E6740_ECResMan_ResourceSource_Close.cpp
// FUNCTION: 0x004E6740
void ECResMan::ResourceSource::Close()
{
    closed = true;
    ResourceMap::Cursor it, saved;
    map.Last(&it);
    while (it.second)
    {
        Resource *resource = it.first->second;
        if (resource)
        {
            if (resource->CanClose())
            {
                ECBase::AssignCursor(saved, it);
                map.Previous(&it);
                map.erase(&saved);
                delete resource;
            }
            else
            {
                map.Previous(&it);
            }
        }
    }
}

// From src/Resources/0x004E6880_ECResMan_ResourceSource_Find.cpp
// FUNCTION: 0x004E6880
Resource *ECResMan::ResourceSource::Find(ECBase::ECString *name)
{
    Resource *result = 0;
    if (!closed && open && !map.empty())
    {
        ECBase::ECString *key = name;
        result = *map.Find(key);
        if (result != 0 && result->length == 0)
        {
            result = 0;
        }
    }
    return result;
}

// FUNCTION: 0x004E68C0 std::vector<ECBase::ECString const>::resize

// FUNCTION: 0x004E69F0 ECBase::ECDynArray<ECBase::ECString const>::ECDynArray(unsigned int)

// FUNCTION: 0x004E6A60
void ECResMan::NameList::Splice(NameList *other)
{
    splice(end(), *other);
}

// From src/Resources/0x004E6A90_ECResMan_ResourceSource_ListNames.cpp
// FUNCTION: 0x004E6A90
bool ECResMan::ResourceSource::ListNames(NameList *names, const ECBase::ECString &type, unsigned char loaded,
                                         bool named)
{
    NameList found((ECBase::ECString()));
    ECBase::ECString suffix;
    unsigned count = type.size();
    if (count > 0)
    {
        type.ToLowerAscii(suffix);
        if (*suffix.c_str() != L'.')
        {
            suffix.Insert(L".", 0);
            ++count;
        }
    }

    ResourceMap::Cursor cursor = map.First();
    while (cursor.second)
    {
        Resource *resource = map.GetValue(cursor);
        const ECBase::ECString *name = map.GetKey(cursor);
        if (resource && !resource->markedForRemoval &&
            (loaded == 0 || (loaded == 1 && resource->UpdateLoadState() == 2)))
        {
            if (count == 0 || resource->name.EndsWith(&suffix, count) == true)
            {
                if (!names->Contains(*name))
                    found.push_back(*name);
            }
        }
        map.Next(cursor);
    }
    names->Splice(&found);
    return true;
}

// From src/Resources/0x004E6C50_ECResMan_ResourceSource_ResourceSource.cpp
// FUNCTION: 0x004E6C50
ECResMan::ResourceSource::ResourceSource(const ECBase::ECString &n, int prio, unsigned char f)
    : name(n), priority(prio), refCount(1), closed(false), open(false), flag6a(f), mutex(true, 0)
{
    mutex.SetLockLevel(0xb);
}

// From src/Resources/0x004E6D10_ECResMan_ResourceSource_ResourceSource.cpp
// FUNCTION: 0x004E6D10
inline ECResMan::ResourceSource::~ResourceSource()
{
    ResMan *mgr = Manager();
    ResourceMap::Cursor pos = map.First();
    while (pos.second)
    {
        const ECBase::ECString *key = map.GetKey(pos);
        mgr->NotifyResourceChanged(key);
        delete map.GetValue(pos);
        map.Next(pos);
    }
    map.clear();
}

// FUNCTION: 0x004E6E30 ECResMan::ResourceSource::`scalar deleting destructor'
