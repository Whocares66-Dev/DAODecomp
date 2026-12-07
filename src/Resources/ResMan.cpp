// The original translation unit of the object 0x004C5390..0x004C89D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "dao_vc8_intrin.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/RIMSource.h"
#include "ECResMan/DirectorySource.h"
#include "ECResMan/DeleteSourceTask.h"
#include "ECResMan/RIMLoadTask.h"
#include "Multithreading/ThreadManager.h"
#include "ECResMan.h"
#include "Math/VectorUA4f.h"
namespace Multithreading { class Task; }
class Resource;

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}

} // namespace ECBase

#undef Yield
#undef FindResource

namespace Multithreading
{
unsigned int GetCurrentThreadId();

void Yield();

} // namespace Multithreading

extern unsigned int g_streamingThreadId;

template __declspec(noinline) std::pair<std::list<ECResMan::ResourceSource *>::iterator, bool>::pair();

typedef Map<unsigned int, void *>::Tree MakerMap;

typedef std::_Tree<std::_Tmap_traits<unsigned int, void *, MakerMap::key_compare, MakerMap::allocator_type, false> >
    MakerTree;

template __declspec(noinline) void std::list<ECBase::ECString>::push_back(const ECBase::ECString &);

extern "C" void __cdecl _invalid_parameter_noinfo();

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

extern ECBase::ECString g_emptyString;

typedef ECResMan::RimMap::Map RimTable;
typedef stdext::_Hmap_traits<ECBase::ECString, ECResMan::RimEntry, RimTable::key_compare, RimTable::allocator_type,
                             false>
    RimTableTraits;

template <> __forceinline RimTableTraits::_Hmap_traits(const key_compare &) : comp()
{
}

typedef StringMap<Core::ListQueue<ECResMan::ResourceSource *> *, ECBase::ECString>::Map SourceQueueTable;
typedef stdext::_Hmap_traits<ECBase::ECString, Core::ListQueue<ECResMan::ResourceSource *> *,
                             SourceQueueTable::key_compare, SourceQueueTable::allocator_type, false>
    SourceQueueTraits;

template <> __forceinline SourceQueueTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <>
__forceinline StringMap<ECResMan::RimEntry, ECBase::ECString>::StringMap(ECResMan::RimEntry fallback)
    : map(Map::key_compare(), Map::allocator_type()), defaultValue(fallback)
{
}

// From src/Resources/0x004C5390_ECResMan_ResMan_Lock.cpp
// FUNCTION: 0x004C5390
bool ECResMan::ResMan::Lock(char tryOnly)
{
    return lockMutex.Lock(tryOnly ? 0 : -1) ? true : false;
}

// From src/Resources/0x004C53B0_ECResMan_ResMan_Unlock.cpp
// FUNCTION: 0x004C53B0
bool ECResMan::ResMan::Unlock()
{
    return lockMutex.Unlock() ? true : false;
}

// From src/Resources/0x004C5400_ECResMan_RIMLoadTask_RIMLoadTask.cpp
// FUNCTION: 0x004C5400
ECResMan::RIMLoadTask::RIMLoadTask(void *source, Multithreading::Task * a, int b) : Multithreading::Task(5)
{
    this->source = source;
    this->a = a;
    this->b = b;
}

// From src/Resources/0x004C5430_ECResMan_DeleteSourceTask_DeleteSourceTask.cpp
// FUNCTION: 0x004C5430
ECResMan::DeleteSourceTask::DeleteSourceTask(Multithreading::Task *source) : Multithreading::Task(7)
{
    unk18 = source;
}

// From src/Resources/0x004C5450_ECResMan_ResMan_ReleaseResource.cpp
// FUNCTION: 0x004C5450
void ECResMan::ResMan::ReleaseResource(Resource *resource)
{
    Resource *r = resource;
    if (r)
    {
        ResourceSource *src = r->source;
        if (src && src->Lock(false))
        {
            r->DropReference();
            src->Unlock();
        }
    }
}

// From src/Resources/0x004C55F0_ECResMan_IsValidResourceName.cpp
// FUNCTION: 0x004C55F0
bool __cdecl ECResMan::IsValidResourceName(const ECBase::ECString &name, bool strictSingleDot)
{
    int length = name.GetLength();
    int lastDot = -1;
    if (length == 0 || length > 32)
        return false;

    for (int i = 0; i < length; ++i)
    {
        wchar_t c = name.CharAt(i);
        if (c == L'.')
        {
            if (lastDot > 0 && strictSingleDot == true)
                return false;
            lastDot = i;
        }
        else if ((c < L'a' || c > L'z') && (c < L'A' || c > L'Z') && (c < L'0' || c > L'9') && c != L'_' && c != L'-' &&
                 c != L'(' && c != L')' && c != L' ')
        {
            return false;
        }
    }
    if (lastDot >= 1 && length - lastDot <= 4)
        return true;
    return false;
}

// FUNCTION: 0x004C56B0
bool ECResMan::ResMan::ListNames(void *names, ECBase::ECString *name, ECBase::ECString *type, void *loaded,
                                 ECBase::ECString *filter)
{
    // The virtual call forwards the stack slot, and the override reads its low
    // byte.
    union {
        bool match;
        unsigned int argument;
    } matchName;
    matchName.match = name->size() != 0;
    bool result = true;
    bool hasFilter = filter->size() != 0;
    ECBase::ECList<ResourceSource *>::Cursor cursor;
    if (Lock(0) == result)
    {
        ResourceSource *source = *sourceList.GetFirst(&cursor);
        while (cursor.second && result == true)
        {
            if (!source->closed)
            {
                if (!matchName.match || source->name == *name)
                {
                    if (!hasFilter || (int)source->name.find(*filter, 0) < 0)
                    {
                        result =
                            source->ListNames(static_cast<NameList *>(names), type,
                                              (unsigned char)(size_t)loaded, matchName.argument);
                    }
                    if (matchName.match == true)
                        break;
                }
            }
            source = *sourceList.GetNext_0xC(&cursor);
        }
        Unlock();
    }
    return result;
}

// From src/Resources/0x004C57A0_ECResMan_ResMan_NotifySourceListeners.cpp
// FUNCTION: 0x004C57A0
void ECResMan::ResMan::NotifySourceListeners(int event, void *source)
{
    typedef void(__stdcall * ListenerFn)(int, void *);
    unsigned count = dynArray.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ListenerFn &fn = i < dynArray.InlineSize() ? dynArray.RawFirst()[i] : ECBase::ECDynArray<ListenerFn>::s_default;
        fn(event, source);
    }
}

// From src/Resources/0x004C5950_ECResMan_ResMan_ResolveFilePath.cpp
// FUNCTION: 0x004C5950
bool ECResMan::ResMan::ResolveFilePath(ECBase::ECString *inOutName)
{
    ECBase::ECList<ResourceSource *>::Cursor pr;
    ECBase::ECString lower;
    inOutName->ToLowerAscii(lower);
    if (Lock(0) == 1)
    {
        ResourceSource *e = *sourceList.GetFirst(&pr);
        while (pr.second)
        {
            if (e->open && !e->closed && (e->GetSortRank() == 0 || e->GetSortRank() == 1) && e->Find(&lower))
            {
                *inOutName = e->name + *inOutName;
                Unlock();
                return true;
            }
            e = *sourceList.GetNext_0xC(&pr);
        }
        Unlock();
    }
    return false;
}

// From src/Resources/0x004C5AB0_ECResMan_ResMan_LoadRimTextures.cpp
// FUNCTION: 0x004C5AB0
void ECResMan::ResMan::LoadRimTextures()
{
    if (Lock(0) == true)
    {
        {
            ECBase::ECList<ResourceSource *>::Cursor it;
            ResourceSource *s = *sourceList.GetFirst(&it);
            while (it.second)
            {
                if (!s->closed && s->GetSortRank() == 2)
                {
                    ((RIMSource *)s)->LoadTextures();
                }
                s = *sourceList.GetNext_0xC(&it);
            }
        }
        Unlock();
        return;
    }
}

// FUNCTION: 0x004C5B30 ECBase::ECDynArray<ECBase::ECString>::Contains

// From src/Resources/0x004C5BA0_ECResMan_ResMan_MakeSource.cpp
// FUNCTION: 0x004C5BA0
ECResMan::ResourceSource *ECResMan::ResMan::MakeSource(ECBase::ECString *path, unsigned int kind, int priority, int d,
                                                       int e)
{
    if (path->size() != 0)
    {
        SourceMakerFn &fp = makerMap.FindValue(kind);
        if (fp != 0)
        {
            ResourceSource *s = fp(path, priority, 0, d, e);
            if (s != 0)
            {
                if (s->open)
                {
                    return s;
                }
                delete s;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x004C5BF0 StringMap<Math::VectorUA4f,ECBase::ECString>::Find
template <>
StringMap<Math::VectorUA4f, ECBase::ECString>::Cursor StringMap<Math::VectorUA4f, ECBase::ECString>::Find(
    const ECBase::ECString &key)
{
    Cursor result;
    Map::iterator it = map.find(key);
    if (it != map.end())
    {
        result.second = true;
        result.first = it;
    }
    return result;
}

template <> inline ECBase::ECList<void *>::ECList(CopyFallback, void *const &value) : defaultValue(value)
{
}

// FUNCTION: 0x004C5C60
template <> Core::ListQueue<void *>::ListQueue(void *fallback) : ECBase::ECList<void *>(CopyFallback(), fallback)
{
}

// FUNCTION: 0x004C5C80
Resource *ECResMan::ResMan::FindResource(const ECBase::ECString &name, int type, Multithreading::Task *arg3, bool wait)
{
    Multithreading::Task *loadArg = arg3;
    ECBase::ECList<ResourceSource *>::Cursor cursor;
    Resource *resource = 0;
    ECBase::ECString lowered;
    name.ToLowerAscii(lowered);
    if (Lock(0))
    {
        typedef Core::ListQueue<ResourceSource *> SourceList;
        typedef StringMap<SourceList *, ECBase::ECString> TypeMap;
        TypeMap::Cursor found = typeMap.Find(lowered.Right(3));
        if (found.second)
        {
            // Preserve VC8's load order for the checked iterator's owner.
            const std::_Container_base *container =
                static_cast<const volatile TypeMap::Map::iterator &>(found.first)._Mycont;
            TypeMap::Map::iterator entry = found.first;
            entry._Mycont = container;
            SourceList *sources = (*entry).second;
            ResourceSource *source = *sources->GetFirst(&cursor);
            while (cursor.second)
            {
                if (!source->closed)
                {
                    resource = source->Find(&lowered);
                    if (resource)
                    {
                        resource->AddReference();
                        break;
                    }
                }
                source = *sources->GetNext_0xC(&cursor);
            }
        }
        Unlock();
        if (resource)
        {
            if (wait)
            {
                while (resource->UpdateLoadState() == 1)
                    Multithreading::Yield();
            }
            if (resource->source->Lock(false))
            {
                if (resource->UpdateLoadState() == 0)
                    resource->StartLoad(type, reinterpret_cast<int>(loadArg), wait);
                resource->source->Unlock();
            }
        }
    }
    return resource;
}

// From src/Resources/0x004C5E40_ECResMan_ResMan_HasResource.cpp
// FUNCTION: 0x004C5E40
bool ECResMan::ResMan::HasResource(const ECBase::ECString &name)
{
    bool found = false;
    ECBase::ECList<ResourceSource *>::Cursor it;
    {
        ECBase::ECString lower;
        name.ToLowerAscii(lower);
        if (Lock(0) == true)
        {
            StringMap<Core::ListQueue<ResourceSource *> *, ECBase::ECString>::Cursor f = typeMap.Find(lower.Right(3));
            if (f.second)
            {
                Core::ListQueue<ResourceSource *> *list = f.first->second;
                ResourceSource *node = *list->GetFirst(&it);
                while (it.second && !found)
                {
                    if (!node->closed)
                    {
                        found = node->Find(&lower) != 0;
                    }
                    node = *list->GetNext_0xC(&it);
                }
            }
            Unlock();
        }
    }
    return *(volatile bool *)&found;
}

// From src/Resources/0x004C5FA0_ECResMan_ResMan_GetRimLoadState.cpp
// FUNCTION: 0x004C5FA0
int ECResMan::ResMan::GetRimLoadState(ECBase::ECString *name)
{
    int result = 0;
    ECBase::ECString key;
    name->ToLowerAscii(key);
    if (rimMutex.Lock(-1) == true)
    {
        StringMap<RimEntry, ECBase::ECString>::Cursor r = rimMap.Find(key);
        if (r.second == 1)
        {
            RimEntry *entry = &r.first->second;
            result = entry->state;
            if (result == 2 && entry->loaded == 0)
            {
                result = 1;
            }
        }
        rimMutex.Unlock();
    }
    return result;
}

// From src/Resources/0x004C6090_ECResMan_ResMan_GetRimSize.cpp
// FUNCTION: 0x004C6090
int ECResMan::ResMan::GetRimSize(ECBase::ECString *name, bool zeroIfMissing)
{
    int result = zeroIfMissing ? 0 : -1;
    ECBase::ECString lower;
    ECBase::ECString *s = name;
    s->ToLowerAscii(lower);
    if (rimMutex.Lock(-1) == true)
    {
        StringMap<RimEntry, ECBase::ECString>::Cursor pair = rimMap.Find(lower);
        if (pair.second == true)
            result = pair.first->second.size;
        rimMutex.Unlock();
    }
    return result;
}

// From src/Resources/0x004C6180_ECResMan_ResMan_SetRimState.cpp
// FUNCTION: 0x004C6180
void ECResMan::ResMan::SetRimState(ECBase::ECString *name, int state)
{
    ECBase::ECString lower;
    ECBase::ECString *s = name;
    s->ToLowerAscii(lower);
    if (rimMutex.Lock(-1) == true)
    {
        StringMap<RimEntry, ECBase::ECString>::Cursor pair = rimMap.Find(lower);
        if (pair.second == true)
        {
            RimEntry *__restrict entry = &pair.first->second;
            entry->state = state;
            if (state != 2)
                entry->loaded = false;
        }
        rimMutex.Unlock();
    }
}

// From src/Resources/0x004C6270_ECResMan_ResMan_IsRimRegistered.cpp
// FUNCTION: 0x004C6270
bool ECResMan::ResMan::IsRimRegistered(ECBase::ECString *name)
{
    bool found = false;
    ECBase::ECString lower;
    ECBase::ECString *s = name;
    s->ToLowerAscii(lower);
    if (rimMutex.Lock(-1) == true)
    {
        StringMap<RimEntry, ECBase::ECString>::Cursor pair = rimMap.Find(lower);
        if (pair.second == 1)
            found = true;
        rimMutex.Unlock();
    }
    return found;
}

// From src/Resources/0x004C6330_ECResMan_ResMan_UnindexSourceByType.cpp
// FUNCTION: 0x004C6330
void ECResMan::ResMan::UnindexSourceByType(ResourceSource *source)
{
    if (source != 0 && source->open != 0)
    {
        unsigned count = source->list.InlineSize();
        for (unsigned i = 0; i < count; ++i)
        {
            const ECBase::ECString *name = i < source->list.InlineSize()
                                               ? static_cast<const ECBase::ECString *>(source->list.RawFirst() + i)
                                               : &ECBase::ECDynArray<ResourceType>::s_default;
            StringMap<Core::ListQueue<ResourceSource *> *, ECBase::ECString>::Cursor r = typeMap.Find(*name);
            if (r.second)
            {
                r.first->second->ListRemoveValue(&source);
            }
        }
    }
}

// FUNCTION: 0x004C6410 StringMap<ECResMan::RimEntry,ECBase::ECString>::Erase
template <>
__declspec(noalias) StringMap<ECResMan::RimEntry, ECBase::ECString>::Cursor StringMap<
    ECResMan::RimEntry, ECBase::ECString>::Erase(Cursor *where)
{
    Cursor next;
    if (where->second)
    {
        where->second = false;
        next.first = map.erase(where->first);
        if (next.first != map.end())
            next.second = true;
    }
    return next;
}

// FUNCTION: 0x004C6490
bool ECResMan::ResMan::SweepClosedSources(bool flag)
{
    static unsigned s_sweepSlice;
    if (sweepSuspendCount > 0)
    {
        return true;
    }
    if (sweepSuspendCount < 0)
    {
        sweepSuspendCount = 0;
    }
    bool result = true;
    if (Lock(1))
    {
        bool sweepAll;
        if (flag == 0 || (sweepAll = false, s_sweepSlice == 0))
        {
            sweepAll = true;
        }
        s_sweepSlice = (s_sweepSlice + 1) % 5;
        typedef ECBase::ECList<ResourceSource *>::Cursor Cursor;
        Cursor cursor;
        ResourceSource *source = *sourceList.GetFirst(&cursor);
        bool valid = cursor.second;
        if (valid == true)
        {
            do
            {
                if (!source->Empty(flag, sweepAll))
                {
                    result = false;
                    break;
                }
                if (!source->closed || !source->map.empty())
                {
                    source = *sourceList.GetNext_0xC(&cursor);
                    valid = cursor.second;
                }
                else
                {
                    UnindexSourceByType(source);
                    delete source;
                    const Cursor *next = &sourceList.erase(&cursor);
                    valid = next->second;
                    cursor.first = next->first;
                    cursor.second = valid;
                    if (valid)
                    {
                        source = *cursor.first;
                    }
                }
            } while (valid == true);
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004C65F0
void ECResMan::ResMan::UnregisterRimsOfSource(void *source)
{
    if (rimMutex.Lock(-1) == true)
    {
        RimMap::Cursor current = rimMap.First();
        if (current.second)
        {
            do
            {
                RimMap::Cursor old(current.first, current.second);
                rimMap.Next(current);
                RimEntry *entry = &rimMap.GetValue(old);
                if (source == entry->source && entry->state != 2 && entry->state != 1)
                    rimMap.Erase(&old);
            } while (current.second == true);
        }
        rimMutex.Unlock();
    }
}

// From src/Resources/0x004C6880_ECResMan_ResMan_RegisterSourceMaker.cpp
// FUNCTION: 0x004C6880
bool ECResMan::ResMan::RegisterSourceMaker(unsigned int kind, void *maker)
{
    bool result = false;
    if (Lock(0) == true)
    {
        if (makerMap.FindValue(kind) == 0)
        {
            makerMap.entries.insert(
                std::pair<const unsigned int, SourceMakerFn>(kind, reinterpret_cast<SourceMakerFn>(maker)));
            result = true;
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004C68E0 std::list<ECBase::ECString>::push_back

// From src/Resources/0x004C6920_ECResMan_ResMan_RescanDirectorySources.cpp
// FUNCTION: 0x004C6920
ECBase::ECDynArray<ECBase::ECString> *ECResMan::ResMan::RescanDirectorySources(
    ECBase::ECDynArray<ECBase::ECString> *names)
{
    ECBase::ECDynArray<ECBase::ECString> *result = 0;
    if (mutex.Lock(-1) == 1)
    {
        if (sourcesOut == 0)
        {
            sourcesOut = new ECBase::ECDynArray<ECBase::ECString>(0);
            ECBase::ECList<ResourceSource *>::Cursor it;
            DirectorySource *src = (DirectorySource *)*sourceList.GetFirst(&it);
            while (it.second)
            {
                if (src->open && !src->closed && (src->GetSortRank() == 0 || src->GetSortRank() == 1) &&
                    names->Contains(src->name) == 1)
                {
                    src->Rescan();
                }
                src = (DirectorySource *)*sourceList.GetNext_0xC(&it);
            }
            result = sourcesOut;
            sourcesOut = 0;
        }
        mutex.Unlock();
    }
    return result;
}

// FUNCTION: 0x004C6A50 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,int,stdext::hash_compare<ECBase::ECString,std::less<ECBase::ECString> >,std::allocator<std::pair<ECBase::ECString const ,int> >,0> >::insert
template StringMap<int, ECBase::ECString>::Cursor StringMap<int, ECBase::ECString>::Map::_Mybase::insert(
    const StringMap<int, ECBase::ECString>::Map::value_type &);

// FUNCTION: 0x004C7000 stdext::_Hash<ECResMan::RimEntry>::_Hash
// FUNCTION: 0x004C77F0
ECResMan::RimMap::RimMap(RimEntry fallback) : StringMap<RimEntry, ECBase::ECString>(fallback)
{
}

template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::Find(const K &key)
{
    Cursor r;
    r.second = false;
    typename Map::iterator i = map.find(key);
    if (i != map.end())
    {
        r.second = true;
        r.first = i;
    }
    return r;
}

// From src/Resources/0x004C7A10_ECResMan_ResMan_ReleaseSourceRef.cpp
// FUNCTION: 0x004C7880
ECResMan::ResMan::ResMan()
    : sweepSuspendCount(0), sourceList(0), typeMap(0), lockMutex(true, 0), makerMap(), rimMap(RimEntry()),
      rimMutex(true, 0), sourcesOut(0), mutex(true, 0), dynArray(0)
{
}

// FUNCTION: 0x004C7990
ECResMan::ResMan *ECResMan::Manager()
{
    static ResMan *s_manager;
    if (s_manager == 0)
    {
        s_manager = new ResMan();
    }
    return s_manager;
}

// FUNCTION: 0x004C7A10
bool ECResMan::ResMan::ReleaseSourceRef(ResourceSource *source)
{
    bool result = false;
    if (Lock(0) == true)
    {
        if (source->GetSortRank() != 2)
        {
            Manager()->NotifySourceListeners(0, source);
        }
        source->RemoveReference();
        if (source->GetReferenceCount() == 0)
        {
            source->Close();
            if (source->map.size() == 0)
            {
                sourceList.ListRemoveValue(&source);
                UnindexSourceByType(source);
                Multithreading::Task *task = new DeleteSourceTask(source);
                if (task != 0)
                {
                    Multithreading::ThreadManager::Get()->QueueTask(task, 0);
                }
            }
        }
        result = true;
    }
    Unlock();
    return result;
}

// From src/Resources/0x004C7B00_ECResMan_ResMan_RegisterRim.cpp
// FUNCTION: 0x004C7B00
bool ECResMan::ResMan::RegisterRim(ResourceSource *source, const ECBase::ECString *name, int priority,
                                   unsigned int flag)
{
    bool result = false;
    ECBase::ECString lowered;
    name->ToLowerAscii(lowered);
    Multithreading::Mutex *mutex = &rimMutex;
    if (mutex->Lock(-1))
    {
        typedef StringMap<RimEntry, ECBase::ECString> RimMapType;
        RimMapType *map = &rimMap;
        RimMapType::Cursor cur = map->Find(lowered);
        bool replace = true;
        if (cur.second == true)
        {
            const RimEntry &existing = cur.first->second;
            // NOTE: ComesBefore (0x004E6660) is inverted and means "sorts after".
            if ((unsigned char)source->ComesBefore(existing.source) != 0 || existing.state == 2 || existing.state == 1)
            {
                replace = false;
            }
        }
        if (replace)
        {
            RimEntry entry;
            entry.source = source;
            entry.state = 0;
            entry.priority = priority;
            entry.size = flag;
            map->map[lowered] = entry;
            result = true;
        }
        mutex->Unlock();
    }
    return result;
}

typedef ECResMan::ResourceSource IndexedSource;

typedef Core::ListQueue<IndexedSource *> IndexedSourceList;

typedef StringMap<IndexedSourceList *, ECBase::ECString> SourceTypeMap;

template __declspec(noinline) void std::list<IndexedSource *>::push_back(IndexedSource *const &);

template <>
inline __declspec(noinline) ECBase::ECList<IndexedSource *>::Cursor ECBase::ECList<IndexedSource *>::Insert(
    IndexedSource *const &value, const Cursor &position)
{
    Cursor inserted;
    if (position.second)
        inserted.first = this->insert(position.first, value);
    else
    {
        this->push_back(value);
        inserted.first = this->end();
        --inserted.first;
    }
    inserted.second = true;
    return inserted;
}

// FUNCTION: 0x004C7C50
void ECResMan::ResMan::IndexSourceByType(ResourceSource *incoming)
{
    ResourceSource *const source = incoming;
    if (!source || !source->open)
        return;
    unsigned int count = source->list.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        SourceTypeMap::Cursor found = typeMap.Find(source->list[i]);
        if (found.second)
        {
            SourceTypeMap::Map::iterator entry = found.first;
            IndexedSourceList *sources = entry->second;
            IndexedSourceList::Cursor position;
            IndexedSourceList::Cursor cursor;
            ResourceSource **first = sources->GetFirst(&cursor);
            bool valid = cursor.second;
            ResourceSource *current = *first;
            while (valid)
            {
                if (!current->closed)
                {
                    if (current->name == source->name)
                        goto nextType;
                    // ComesBefore (0x004E6660) means "sorts after": insert `source` before `current`.
                    if (static_cast<char>(current->ComesBefore(source)))
                    {
                        position.first = cursor.first;
                        position.second = valid;
                        break;
                    }
                }
                ResourceSource **next = sources->GetNext_0xC(&cursor);
                valid = cursor.second;
                // Read the cursor validity before dereferencing the returned slot.
                _ReadWriteBarrier();
                current = *next;
            }
            if (position.second)
                sources->Insert(incoming, position);
            else
                sources->push_back(incoming);
        }
        else
        {
            IndexedSourceList *sources = new IndexedSourceList(0);
            sources->push_back(incoming);
            typeMap.map[source->list[i]] = sources;
        }
    nextType:
        continue;
    }
}

struct ResManCursorSlot
{
    ECBase::ECList<ECResMan::ResourceSource *>::Cursor *slot;
};

static __forceinline void *operator new(size_t, ResManCursorSlot dst)
{
    return dst.slot;
}

// FUNCTION: 0x004C7EA0
bool ECResMan::ResMan::AddSource(const ECBase::ECString *name, unsigned int key, int priority, void *skip,
                                 ResourceSource **out, int flags, int baseArg)
{
    ResMan *owner = this;
    ResMan *self = owner;
    if (!name->size())
        return false;
    SourceMakerFn maker = owner->makerMap.FindValue(key);
    if (!maker)
        return false;
    bool &result = *(bool *)&key;
    result = false;
    bool needMake = true;
    ECBase::ECList<ResourceSource *>::Cursor pr;
    ResourceSource **output = static_cast<ResourceSource **volatile &>(out);
    ResourceSource *source = 0;
    ResourceSource *other = source;
    if (output)
        other = source = *output;
    if (!source || source->open != 1)
    {
        if (owner->Lock(0) == true)
        {
            ResourceSource *cur = *owner->sourceList.GetFirst(&pr);
            while (pr.second)
            {
                if (!cur->closed && cur->name == *name)
                {
                    cur->AddReference();
                    needMake = false;
                    result = true;
                    if (output)
                        *output = cur;
                    break;
                }
                cur = *owner->sourceList.GetNext_0xC(&pr);
            }
            self->Unlock();
            owner = self;
        }
        if (needMake == true)
            other = source = maker(name, priority, skip, flags, baseArg);
    }

    if (source)
    {
        if (source->open == 1)
        {
            if (owner->Lock(0) == true)
            {
                ECBase::ECList<ResourceSource *>::Cursor pr2;
                ResourceSource **next = owner->sourceList.GetFirst(&pr);
                bool valid = *(volatile bool *)&pr.second;
                ResourceSource *cur = *next;
                while (valid)
                {
                    if (!cur->closed)
                    {
                        if (cur->name == *name)
                        {
                            cur->AddReference();
                            delete source;
                            source = 0;
                            owner = self;
                            goto done;
                        }
                        // ComesBefore (0x004E6660) means "sorts after": insert `source` before `cur`.
                        if ((char)cur->ComesBefore(source))
                        {
                            pr2.first = pr.first;
                            pr2.second = valid;
                            break;
                        }
                    }
                    next = owner->sourceList.GetNext_0xC(&pr);
                    valid = *(volatile bool *)&pr.second;
                    cur = *next;
                }
                if (pr2.second)
                {
                    ResManCursorSlot slot = {&pr};
                    new (slot) ECBase::ECList<ResourceSource *>::Cursor(owner->sourceList.Insert(other, pr2));
                }
                else
                    owner->sourceList.push_back(other);
                owner = self;
                result = true;
                owner->IndexSourceByType(source);
                ResourceSource **finishedOutput = static_cast<ResourceSource **volatile &>(out);
                if (finishedOutput)
                    *finishedOutput = source;
            done:
                owner->Unlock();
                owner->NotifySourceListeners(0, source);
            }
        }
        else
            delete source;
    }
    return result;
}

// From src/Resources/0x004C80F0_ECResMan_ResMan_ReleaseSource.cpp
// FUNCTION: 0x004C80F0
bool ECResMan::ResMan::ReleaseSource(const ECBase::ECString &name)
{
    bool released = false;
    ECBase::ECList<ResourceSource *>::Cursor it;
    if (Lock(0) == true)
    {
        ResourceSource *source = *sourceList.GetFirst(&it);
        if (it.second)
        {
            while (true)
            {
                bool eq = source->name.operator==(name);
                if (eq && !source->closed)
                {
                    ReleaseSourceRef(source);
                    released = true;
                    break;
                }
                source = *sourceList.GetNext_0xC(&it);
                if (!it.second)
                    break;
            }
        }
        Unlock();
    }
    return released;
}

template __forceinline RimTable::value_type &RimTable::iterator::operator*() const;

template __forceinline const RimTable::value_type &RimTable::const_iterator::operator*() const;

// FUNCTION: 0x004C8190
bool ECResMan::ResMan::FinishRimLoad(void *source, Multithreading::Task * a, int b)
{
    volatile bool ok = false;
    RIMSource *rim = static_cast<RIMSource *>(source);
    ResourceSource *src = rim;
    if (src->Lock(false))
    {
        if (!rim->OpenFile())
            return false;
        {
            if (rim->LoadDirectory() > 0)
            {
                rim->SetManagerState(1);
                if (rim->StartLoad(false, reinterpret_cast<void *>(a), reinterpret_cast<void *>(b)))
                {
                    rim->Pump();
                    ok = true;
                }
            }
            src->Unlock();
            if (*(bool *)&ok)
            {
                int priority = src->priority;
                ResourceSource *local = src;
                ECBase::ECString *name = &src->name;
                AddSource(name, src->GetSortRank(), priority, 0, &local, 0, 0);
                ECBase::ECString lower;
                src->GetFileName().ToLowerAscii(lower);
                rimMutex.Lock(-1);
                RimMap::Cursor result = rimMap.Find(lower);
                if (result.second == true)
                    (*result.first).second.loaded = true;
                rimMutex.Unlock();
            }
        }
    }
    return ok;
}

// From src/Resources/0x004C8330_ECResMan_ResMan_ReleaseRim.cpp
// FUNCTION: 0x004C8330
bool ECResMan::ResMan::ReleaseRim(const ECBase::ECString &name)
{
    bool flag = false;
    ECBase::ECString lower;
    name.ToLowerAscii(lower);
    ECBase::ECString result;
    if (rimMutex.Lock(-1) == 1)
    {
        StringMap<RimEntry, ECBase::ECString>::Cursor p = rimMap.Find(lower);
        if (p.second == 1)
        {
            ECBase::ECString *lhs = &p.first->second.source->name;
            result = *lhs + name;
        }
        else if (!IsGpuRimName(&name))
        {
            ECBase::ECString gpu(name);
            GpuRimName(&gpu);
            if (gpu.size() != 0)
            {
                rimMutex.Unlock();
                return ReleaseRim(gpu);
            }
        }
        rimMutex.Unlock();
    }
    if (result.size() != 0)
    {
        flag = ReleaseSource(result);
    }
    return flag;
}

// From src/Resources/0x004C8520_ECResMan_RIMLoadTask_Execute.cpp
// FUNCTION: 0x004C8520
int ECResMan::RIMLoadTask::Execute(float)
{
    ResMan *r = Manager();
    r->FinishRimLoad(this->source, this->a, this->b);
    delete this;
    return 3;
}

// From src/Resources/0x004C8550_ECResMan_ResMan_LoadRim.cpp
// FUNCTION: 0x004C8550
bool ECResMan::ResMan::LoadRim(ECBase::ECString *name, bool async, Multithreading::Task *a, void *b, int offsetOverride, int c, int d)
{
    bool result = false;
    ECBase::ECString lower;
    name->ToLowerAscii(lower);
    bool gpu = IsGpuRimName(name);
    bool found = false;
    ECBase::ECString path;
    int offset = 0;
    int state = 0;

    if (rimMutex.Lock(-1) == true)
    {
        {
            StringMap<RimEntry, ECBase::ECString>::Cursor p = rimMap.Find(lower);
            if (p.second == true)
            {
                found = true;
                RimEntry &entry = p.first->second;
                const ECBase::ECString &baseDir = entry.source->name;
                path = baseDir + *name;
                offset = entry.priority;
                state = entry.state;
            }
        }
        rimMutex.Unlock();
        if (found)
        {
            if (offsetOverride != -1)
            {
                offset = offsetOverride;
            }
            ResourceSource *source = 0;
            if (state == 0)
            {
                source = MakeSource(&path, 2, offset, 0, 0);
            }
            else if (Lock(0) == true)
            {
                ECBase::ECList<ResourceSource *>::Cursor it;
                ResourceSource *cur = *sourceList.GetFirst(&it);
                while (it.second)
                {
                    if (!cur->closed && cur->name == path)
                    {
                        source = cur;
                        break;
                    }
                    cur = *sourceList.GetNext_0xC(&it);
                }
                Unlock();
            }
            if (source && source->open && state != 2 && source->GetReferenceCount() == 1)
            {
                ((RIMSource *)source)->word114 = c;
                ((RIMSource *)source)->word118 = d;
                if (async && g_streamingThreadId != -1 && Multithreading::GetCurrentThreadId() != g_streamingThreadId)
                {
                    RIMLoadTask *task = new RIMLoadTask(source, (int)a, (int)b);
                    if (task)
                    {
                        SetRimState(name, 1);
                        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
                        return true;
                    }
                }
                result = FinishRimLoad(source, (int)a, (int)b);
            }
        }
        else
        {
            goto missing;
        }
    }
    else
    {
    missing:
        if (!gpu)
        {
            ECBase::ECString gpuName(*name);
            GpuRimName(&gpuName);
            if (gpuName.size() != 0)
            {
                return LoadRim(&gpuName, async, a, b, offsetOverride, c, d);
            }
        }
    }
    if (result && !async)
    {
        while (GetRimLoadState(name) == 1)
        {
            Multithreading::Yield();
        }
        if (!gpu)
        {
            ECBase::ECString gpuName(*name);
            GpuRimName(&gpuName);
            while (GetRimLoadState(&gpuName) == 1)
            {
                Multithreading::Yield();
            }
        }
    }
    return result;
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
__declspec(noinline) void ECResMan::ResMan::NotifyResourceChanged(const ECBase::ECString *)
{
}

template StringMap<Core::ListQueue<ECResMan::ResourceSource *> *, ECBase::ECString>::~StringMap();
template StringMap<unsigned int, ECBase::ECString>::~StringMap();
template StringMap<ECBase::ECDynArray<unsigned int> *, ECBase::ECString>::~StringMap();
template StringMap<ECResMan::RimEntry, ECBase::ECString>::~StringMap();
