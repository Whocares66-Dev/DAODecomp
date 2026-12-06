// The original translation unit of the object 0x004E6550..0x004E6EE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECResMan/ResourceSource.h"
#include "ECResMan/NameList.h"

template __declspec(noinline) void std::list<ECBase::ECString>::push_back(const ECBase::ECString &);

extern "C" void __cdecl _invalid_parameter_noinfo();

#include "ECResMan/ResMan.h"
#include <stddef.h>

namespace
{
typedef ECResMan::ResourceSource StdLayoutClass0;

typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x4 ? 1 : -1];

typedef char StdOffset0_map[offsetof(StdLayoutClass0, map) == 0x20 ? 1 : -1];

typedef char StdOffset0_list[offsetof(StdLayoutClass0, list) == 0x50 ? 1 : -1];

typedef char StdOffset0_priority[offsetof(StdLayoutClass0, priority) == 0x60 ? 1 : -1];

typedef char StdOffset0_refCount[offsetof(StdLayoutClass0, refCount) == 0x64 ? 1 : -1];

typedef char StdOffset0_closed[offsetof(StdLayoutClass0, closed) == 0x68 ? 1 : -1];

typedef char StdOffset0_open[offsetof(StdLayoutClass0, open) == 0x69 ? 1 : -1];

typedef char StdOffset0_flag6a[offsetof(StdLayoutClass0, flag6a) == 0x6A ? 1 : -1];

typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x6C ? 1 : -1];

} // namespace

#include <algorithm>

// FUNCTION: 0x004E6550
bool ECResMan::ResourceSource::ReplaceBufferIfValid(Resource *resource, unsigned int a, unsigned int b, unsigned int c)
{
    if (resource != 0)
    {
        return resource->ReplaceBuffer(a, b, (void *)c);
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
        refCount++;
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
            refCount = refCount - 1;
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

// From src/Resources/0x004E6660_ECResMan_ResourceSource_ComesBefore.cpp
// NOTE: Inverted DAOAddressLibrary name — semantically "SortsAfter": true when
// this source sorts after `other` (higher priority number, higher sort rank, or
// lexicographically smaller name).
// FUNCTION: 0x004E6660
int ECResMan::ResourceSource::ComesBefore(void *other)
{
    ResourceSource *o = (ResourceSource *)other;
    unsigned int otherPriority = o->priority;
    return (priority > otherPriority) || (priority == o->priority && GetSortRank() > o->GetSortRank()) ||
           (priority == o->priority && GetSortRank() == o->GetSortRank() && name < o->name);
}

template <>
inline std::list<ECBase::ECString>::iterator std::find<std::list<ECBase::ECString>::iterator, ECBase::ECString>(
    std::list<ECBase::ECString>::iterator _First, std::list<ECBase::ECString>::iterator _Last,
    const ECBase::ECString &_Val)
{
    _ASSIGN_FROM_BASE(_First, std::_Find(_CHECKED_BASE(_First), _CHECKED_BASE(_Last), _Val));
    return _First;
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
                saved.first = it.first;
                saved.second = it.second;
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
void *ECResMan::ResourceSource::Find(void *name)
{
    void *result = 0;
    if (!closed && open && !map.empty())
    {
        void *key = name;
        void **p = (void **)map.Find((ECBase::ECString *const &)key);
        result = *p;
        if (result != 0 && ((Resource *)result)->length == 0)
        {
            result = 0;
        }
    }
    return result;
}

// FUNCTION: 0x004E6A60
void ECResMan::NameList::Splice(NameList *other)
{
    splice(end(), *other);
}

template <> __forceinline ECBase::ECList<ECBase::ECString>::~ECList()
{
}

__forceinline Core::ListQueue<ECBase::ECString>::~ListQueue()
{
}

__forceinline Core::ListQueue<ECBase::ECString>::ListQueue(CopyFallback tag, const ECBase::ECString &value)
    : ECBase::ECList<ECBase::ECString>(tag, value)
{
}

// From src/Resources/0x004E6A90_ECResMan_ResourceSource_ListNames.cpp
// FUNCTION: 0x004E6A90
bool ECResMan::ResourceSource::ListNames(NameList *names, ECBase::ECString *type, unsigned char loaded, unsigned unread)
{
    NameList found((ECBase::ECString()));
    ECBase::ECString suffix;
    ECBase::ECString *typeName = reinterpret_cast<ECBase::ECString *>(type);
    unsigned count = typeName->size();
    if (count > 0)
    {
        typeName->ToLowerAscii(suffix);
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
        const ECBase::ECString *name = static_cast<const ECBase::ECString *>(map.GetKey(cursor));
        if (resource && !resource->markedForRemoval &&
            (loaded == 0 || (loaded == 1 && resource->UpdateLoadState() == 2)))
        {
            if (count == 0 || resource->name.EndsWith((void *)&suffix, count) == true)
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
    : name(n), map(), list(0), priority(prio), refCount(1), closed(false), open(false), flag6a(f), mutex(true, 0)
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
