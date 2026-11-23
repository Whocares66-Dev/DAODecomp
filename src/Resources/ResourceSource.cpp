#include "ECMemory/StringAllocator.h"
#include <string>

// The shared ECString declaration omits the engine's member operator<.
// Use its real VC8 pool-string base here while keeping that declaration local.
namespace ECBase {
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > PoolString;
class ECString : public PoolString {
public:
    ECString();
    ECString(const ECString&);
    ~ECString();
    int FUN_004C10F0(const wchar_t*, unsigned);
    ECString CheckedSubstring(unsigned, unsigned) const;
    bool operator<(const ECString*) const;
    bool EndsWith(void*, unsigned);
    void Insert(const wchar_t*, unsigned);
};
}

#include <hash_map>

// Local declarations keep the pool-string migration independent of shared includers.
#include <string>
#include <utility>
#include <vector>
#include "Multithreading/Mutex.h"

template<> void std::list<ECBase::ECString>::push_back(const ECBase::ECString&);

namespace ECBase {
template<class Key> struct ECHashParams {};
}

class String : public ECBase::ECString {
public:
    ECBase::ECString* ToLowerAscii(ECBase::ECString*);
};

class ResourceName : public ECBase::ECString {
public:
    __forceinline bool EndsWith(const ECBase::ECString& suffix, unsigned count) {
        return ECBase::ECString::EndsWith((void*)&suffix, count);
    }
};

class Resource {
public:
    ~Resource();
    int UpdateLoadState();
    static void operator delete(void*);

    __forceinline bool CanClose() {
        if (referenceCount > 0 && UpdateLoadState() != 1)
            return false;
        return true;
    }

    ResourceName name;                       // +0x00
    char pad1C[0x38 - 0x1c];
    unsigned short referenceCount;               // +0x38
    unsigned char unk3A;
};

namespace ECBase {
template<class Key, class Value, class Params>
class ECHashMap : public stdext::hash_map<Key, Value> {
public:
    typedef stdext::hash_map<Key, Value> Base;
    typedef typename Base::iterator Iterator;
    typedef std::pair<Iterator, bool> Cursor;

    void Previous(Cursor* cursor) {
        if (cursor->second) {
            if (cursor->first == Base::begin()) {
                cursor->second = false;
                return;
            }
            --cursor->first;
        }
    }

    Cursor erase(Cursor* cursor);

    __forceinline void Last(Cursor* cursor) {
        cursor->second = false;
        if (!empty()) {
            cursor->first = end();
            cursor->second = true;
        }
        Previous(cursor);
    }

    __forceinline Cursor First() {
        Cursor cursor;
        if (!empty()) {
            cursor.first = begin();
            cursor.second = true;
        }
        return cursor;
    }

    __forceinline const Key& GetKey(Cursor& cursor) {
        return cursor.second ? cursor.first->first : unk28;
    }

    __forceinline Value& GetValue(Cursor& cursor) {
        return cursor.second ? cursor.first->second : unk2C;
    }

    __forceinline void Next(Cursor& cursor) {
        if (cursor.second) {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }

    Key unk28;
    Value unk2C;
};
}

namespace ECResMan {
class NameList {
public:
    NameList(ECBase::ECString name = ECBase::ECString());
    ~NameList();
    void Splice(NameList*);
    bool Contains(const ECBase::ECString&);

    std::list<ECBase::ECString> items;
    ECBase::ECString name;
};

class ResourceMap : public ECBase::ECHashMap<ECBase::ECString*, Resource*, ECBase::ECHashParams<ECBase::ECString*> > {
public:
    ResourceMap(const unsigned char&, const unsigned char&) {
        unk28 = 0;
        unk2C = 0;
    }
    void** Find(void*);

    typedef Cursor Position;
    __forceinline Position FirstPosition() { return First(); }
    __forceinline int Key(const Position& p) {
        return (int)(p.second ? p.first->first : unk28);
    }
    __forceinline Resource* const& Value(const Position& p) {
        return p.second ? p.first->second : unk2C;
    }
    __forceinline void Next(Position& p) {
        ECBase::ECHashMap<ECBase::ECString*, Resource*, ECBase::ECHashParams<ECBase::ECString*> >::Next(p);
    }
};

class ResourceSource {
public:
    ResourceSource(const ECBase::ECString&, int, unsigned char);
    virtual ~ResourceSource();
    virtual bool RequestRead(Resource*, unsigned int, unsigned int, bool) = 0;
    virtual void* Find(void*);
    virtual bool Empty(bool, bool) = 0;
    virtual bool Add(void*, unsigned int) = 0;
    virtual bool ListNames(NameList*, String*, unsigned char, unsigned int);
    virtual bool Decrypt(void*, unsigned int);
    virtual void Close();
    virtual int GetSortRank() = 0;

    ECBase::ECString GetFileName();
    bool Lock(bool);
    bool Unlock();
    void AddReference();
    void RemoveReference();
    int GetReferenceCount();
    int ComesBefore(void*);

    ECBase::ECString name;                           // +0x04
    ResourceMap map;                             // +0x20
    std::vector<ECBase::ECString, ECMemory::StringAllocator<ECBase::ECString> > list;               // +0x50
    unsigned int priority;                      // +0x60
    int refCount;                               // +0x64
    bool closed;                                // +0x68
    bool open;                                  // +0x69
    unsigned char flag6a;
    Multithreading::Mutex mutex;                // +0x6C
};
}


typedef stdext::hash_map<ECBase::ECString*, Resource*> CheckedMap;

typedef CheckedMap::_Mybase CheckedHash;

template<> CheckedHash::iterator CheckedHash::erase(CheckedHash::iterator);

namespace ECBase {
template<class Key, class Value, class Params>
typename ECHashMap<Key, Value, Params>::Cursor
ECHashMap<Key, Value, Params>::erase(Cursor* cursor) {
    Cursor result;
    if (cursor->second) {
        cursor->second = false;
        result.first = Base::erase(cursor->first);
        if (result.first != Base::end())
            result.second = true;
    }
    return result;
}
}

struct Stub {
    void NoOp_4(int x);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECResMan {
class ResMan {
public:
    void NoOp_4(int key);
};
}

namespace ECResMan {
ResMan* __cdecl Manager();
}

#include <stddef.h>
namespace {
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
}

// From src/Resources/0x004CC1E0_ECResMan_ResourceSource_GetFileName.cpp
// FUNCTION: 0x004CC1E0
ECBase::ECString ECResMan::ResourceSource::GetFileName() {
    int pos = name.FUN_004C10F0(L"\\:", 0xffffffff);
    if (pos > 0) {
        return name.CheckedSubstring(pos + 1, 0xffffffff);
    }
    return name;
}

// From src/Resources/0x004E6580_ECResMan_ResourceSource_Lock.cpp
// FUNCTION: 0x004E6580
bool ECResMan::ResourceSource::Lock(bool block) {
    return mutex.Lock(block ? 0 : -1) != 0;
}

// From src/Resources/0x004E65A0_ECResMan_ResourceSource_Unlock.cpp
// FUNCTION: 0x004E65A0
bool ECResMan::ResourceSource::Unlock() {
    return mutex.Unlock() != 0;
}

// From src/Resources/0x004E65B0_ECResMan_ResourceSource_AddReference.cpp
// FUNCTION: 0x004E65B0
void ECResMan::ResourceSource::AddReference() {
    if (Lock(false)) {
        refCount++;
        Unlock();
    }
}

// From src/Resources/0x004E65D0_ECResMan_ResourceSource_RemoveReference.cpp
// FUNCTION: 0x004E65D0
void ECResMan::ResourceSource::RemoveReference() {
    if (Lock(false)) {
        if (refCount > 0) {
            refCount = refCount - 1;
        }
        Unlock();
    }
}

// From src/Resources/0x004E6600_ECResMan_ResourceSource_GetReferenceCount.cpp
// FUNCTION: 0x004E6600
int ECResMan::ResourceSource::GetReferenceCount() {
    int count = 0;
    if (Lock(false)) {
        count = refCount;
        Unlock();
    }
    return count;
}

// From src/Resources/0x004E6660_ECResMan_ResourceSource_ComesBefore.cpp
// FUNCTION: 0x004E6660
int ECResMan::ResourceSource::ComesBefore(void* other) {
    ResourceSource* o = (ResourceSource*)other;
    unsigned int otherPriority = o->priority;
    return (priority > otherPriority)
        || (priority == o->priority && GetSortRank() > o->GetSortRank())
        || (priority == o->priority && GetSortRank() == o->GetSortRank() && name.operator<(&o->name));
}

// From src/Resources/0x004E6740_ECResMan_ResourceSource_Close.cpp
// FUNCTION: 0x004E6740
void ECResMan::ResourceSource::Close() {
    closed = true;
    ResourceMap::Cursor it, saved;
    map.Last(&it);
    while (it.second) {
        Resource* resource = it.first->second;
        if (resource) {
            if (resource->CanClose()) {
                saved.first = it.first;
                saved.second = it.second;
                map.Previous(&it);
                map.erase(&saved);
                delete resource;
            } else {
                map.Previous(&it);
            }
        }
    }
}

// From src/Resources/0x004E6880_ECResMan_ResourceSource_Find.cpp
// FUNCTION: 0x004E6880
void* ECResMan::ResourceSource::Find(void* name) {
    void* result = 0;
    if (!closed && open && *(int*)((char*)&map + 0x0c) != 0) {
        void* key = name;
        void** p = map.Find(&key);
        result = *p;
        if (result != 0 && *(int*)((char*)result + 0x30) == 0) {
            result = 0;
        }
    }
    return result;
}

// From src/Resources/0x004E6A90_ECResMan_ResourceSource_ListNames.cpp
// FUNCTION: 0x004E6A90
bool ECResMan::ResourceSource::ListNames(NameList* names, String* type, unsigned char loaded, unsigned unread) {
    NameList found;
    ECBase::ECString suffix;
    unsigned count = type->size();
    if (count > 0) {
        type->ToLowerAscii(&suffix);
        if (*suffix.c_str() != L'.') {
            suffix.Insert(L".", 0);
            ++count;
        }
    }

    ResourceMap::Cursor cursor = map.First();
    while (cursor.second) {
        Resource* resource = map.GetValue(cursor);
        const ECBase::ECString* name = static_cast<const ECBase::ECString*>(map.GetKey(cursor));
        if (resource && !resource->unk3A &&
            (loaded == 0 || (loaded == 1 && resource->UpdateLoadState() == 2))) {
            if (count == 0 || resource->name.EndsWith(suffix, count) == true) {
                if (!names->Contains(*name))
                    found.items.push_back(*name);
            }
        }
        map.Next(cursor);
    }
    names->Splice(&found);
    return true;
}

// From src/Resources/0x004E6C50_ECResMan_ResourceSource_ResourceSource.cpp
// FUNCTION: 0x004E6C50
ECResMan::ResourceSource::ResourceSource(const ECBase::ECString& n, int prio, unsigned char f)
    : name(n), map(f, f), list(0), priority(prio),
      refCount(1), closed(false), open(false), flag6a(f), mutex(true, 0) {
    ((Stub*)&mutex)->NoOp_4(0xb);
}

// From src/Resources/0x004E6D10_ECResMan_ResourceSource_ResourceSource.cpp
// FUNCTION: 0x004E6D10
ECResMan::ResourceSource::~ResourceSource() {
    ResMan* mgr = Manager();
    ResourceMap::Position pos = map.FirstPosition();
    while (pos.second) {
        int key = map.Key(pos);
        mgr->NoOp_4(key);
        delete map.Value(pos);
        map.Next(pos);
    }
    map.clear();
}


