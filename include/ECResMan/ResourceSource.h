#pragma once

// ECResMan::ResourceSource: a place resources are read from (an ERF/RIM archive or a directory). vftable 0x00AF1190.
// Layout: the address library's structs.csv rows, checked by src/Resources/ResourceSource.cpp's offset asserts and its
// functions (0x004E6580..0x004E6D10). The resource map's keys are the resources' own names (ECString*).
#include <list>
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Resource.h"

class String;

namespace ECResMan {

// a name list the sources fill (NameList 0x004DFA60, ~NameList 0x004DFAE0, Contains 0x004E66D0, Splice 0x004E6A60)
class NameList {
public:
    NameList(ECBase::ECString name = ECBase::ECString());
    ~NameList();
    void Splice(NameList* other);
    bool Contains(const ECBase::ECString& name);

    std::list<ECBase::ECString> items;
    ECBase::ECString name;
};

// the source's resources by name: Find 0x004CEF10, Remove 0x004CEF80, Add 0x004D0030 (out of line)
class ResourceMap : public ECBase::ECHashMap<ECBase::ECString*, Resource*> {
public:
    Resource** Find(ECBase::ECString* const& key);  // 0x004CEF10: the value's address, or the default's
    void Remove(ECBase::ECString* const& key);  // 0x004CEF80: erases the entry and deletes its resource
    bool Add(ECBase::ECString* const& key, Resource* const& val);  // 0x004D0030
};

class ResourceSource {
public:
    ResourceSource(const ECBase::ECString& name, int priority, unsigned char flag);  // 0x004E6C50
    virtual ~ResourceSource();                                                      // 0x004E6D10
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool wait) = 0;
    virtual void* Find(void* name);                                                 // 0x004E6880
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* resource, unsigned int a) = 0;
    virtual bool ListNames(NameList* names, String* type, unsigned char loaded, unsigned int unread);  // 0x004E6A90
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();                                                           // 0x004E6740
    virtual int GetSortRank() = 0;

    ECBase::ECString GetFileName();   // 0x004CC1E0
    bool Lock(bool block);            // 0x004E6580
    bool Unlock();                    // 0x004E65A0
    void AddReference();              // 0x004E65B0
    void RemoveReference();           // 0x004E65D0
    int GetReferenceCount();          // 0x004E6600
    int ComesBefore(void* other);     // 0x004E6660
    bool ReplaceBufferIfValid(Resource* resource, unsigned int a, unsigned int b, unsigned int c);  // 0x004E6550

    ECBase::ECString name;                                                     // +0x04
    ResourceMap map;                                                           // +0x20
    ECBase::ECDynArray<ECBase::ECString> list;  // +0x50
    unsigned int priority;                                                     // +0x60
    int refCount;                                                              // +0x64
    bool closed;                                                               // +0x68
    bool open;                                                                 // +0x69
    unsigned char flag6a;                                                      // +0x6A
    Multithreading::Mutex mutex;                                               // +0x6C
};

}
