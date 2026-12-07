#pragma once

// ECResMan::ResourceSource: a place resources are read from (an ERF/RIM archive
// or a directory). vftable 0x00AF1190. Layout: the address library's
// structs.csv rows, checked by src/Resources/ResourceSource.cpp's offset
// asserts and its functions (0x004E6580..0x004E6D10). The resource map's keys
// are the resources' own names (ECString*).
#include <list>
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Resource.h"
namespace Multithreading { class Task; }

namespace ECBase
{
class ECString;
}

namespace ECResMan
{

class NameList;

struct ResourceType : public ECBase::ECString
{
    using ECBase::ECString::operator=;
};

// the source's resources by name: Find 0x004CEF10, Remove 0x004CEF80, Add
// 0x004D0030 (out of line)
class ResourceMap : public ECBase::ECHashMap<ECBase::ECString *, Resource *>
{
  public:
    void GetFirst(Cursor &cursor);                 // 0x004CD5E0
    void Advance(Cursor &cursor);                  // 0x0084CBF0
    Resource **Find(ECBase::ECString *const &key); // 0x004CEF10: the value's address, or the default's
    void Remove(ECBase::ECString *const &key);     // 0x004CEF80: erases the entry and deletes its resource
    bool Add(ECBase::ECString *const &key, Resource *const &val); // 0x004D0030
};

class ResourceSource
{
  public:
    ResourceSource(const ECBase::ECString &name, int priority,
                   unsigned char flag); // 0x004E6C50
    virtual ~ResourceSource();          // 0x004E6D10
    virtual bool RequestRead(Resource *resource, unsigned int a, Multithreading::Task * b, bool wait) = 0;
    virtual Resource *Find(ECBase::ECString *name); // 0x004E6880
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(ECBase::ECString *resource, unsigned int a) = 0;
    virtual bool ListNames(NameList *names, ECBase::ECString *type, unsigned char loaded,
                           unsigned int unread); // 0x004E6A90
    virtual bool Decrypt(unsigned char *bytes, unsigned int size);
    virtual void Close(); // 0x004E6740
    virtual int GetSortRank() = 0;

    ECBase::ECString GetFileName(); // 0x004CC1E0
    bool Lock(bool block);          // 0x004E6580
    bool Unlock();                  // 0x004E65A0
    void AddReference();            // 0x004E65B0
    void RemoveReference();         // 0x004E65D0
    int GetReferenceCount();        // 0x004E6600
    // 0x004E6660 (DAOAddressLibrary name: ComesBefore — NOTE: inverted name!).
    // Actually means SortsAfter: returns non-zero when this source has a higher
    // priority number, higher sort rank, or lexicographically smaller name than
    // `other`. Callers insert a new source before the first existing source for
    // which this returns true.
    int ComesBefore(void *other); // 0x004E6660
    bool ReplaceBufferIfValid(Resource *resource, unsigned int a, unsigned int b,
                              unsigned char * c); // 0x004E6550

    ECBase::ECString name;                 // +0x04
    ResourceMap map;                       // +0x20
    ECBase::ECDynArray<ResourceType> list; // +0x50 (s_default 0x00C2BE34)
    unsigned int priority;                 // +0x60
    int refCount;                          // +0x64
    bool closed;                           // +0x68
    bool open;                             // +0x69
    unsigned char flag6a;                  // +0x6A
    Multithreading::Mutex mutex;           // +0x6C
};

} // namespace ECResMan
