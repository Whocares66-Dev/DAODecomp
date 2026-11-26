#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include <new>
#include <string>
#include "ECBase/ECString.h"

namespace Multithreading {

}

namespace ECResMan {
struct TaskData {
    int unk0;
    int unk4;
    Multithreading::Mutex mutex;
};

struct RIMSource {
    int pad0[0xd8 / 4];
    TaskData* task;
    int pad1[(0xfc - 0xd8 - 4) / 4];
    int loadPhase;
    void SetLoadPhase(int phase);
};
}

template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);



namespace ResourceArray {
struct Entry {
        std::wstring name;
        int unk1C;
        int unk20;
        int unk24;
        int unk28;
        int unk2C;
        int unk30;
        int unk34;
        unsigned short unk38;
        unsigned char unk3A;
        unsigned char unk3B;
        unsigned char unk3C;
        unsigned char unk3D;
        char pad3E[2];
        __forceinline Entry(const Entry& o) : name(o.name) {
            unk1C = o.unk1C;
            unk20 = o.unk20;
            unk24 = o.unk24;
            unk28 = o.unk28;
            unk2C = o.unk2C;
            unk30 = o.unk30;
            unk34 = o.unk34;
            unk38 = o.unk38;
            unk3A = o.unk3A;
            unk3B = o.unk3B;
            unk3C = o.unk3C;
            unk3D = o.unk3D;
        }
    };
Entry* CopyToNew(Entry* first, Entry* last, Entry* dest);
}

namespace ECResMan {
class ResourceMap {
public:
    void* Find(void* key);
};

class DirectorySource {
public:
    virtual ~DirectorySource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, void* without);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    virtual bool Remove(void* name);
    char pad0[0x1C];
    ResourceMap map20;
};
}

// From src/Resources/0x004CC680_ECResMan_RIMSource_SetLoadPhase.cpp
// FUNCTION: 0x004CC680
void ECResMan::RIMSource::SetLoadPhase(int phase)
{
    if (task != 0) {
        task->mutex.Lock(-1);
        loadPhase = phase;
        task->mutex.Unlock();
        return;
    }
    loadPhase = phase;
}

// From src/Resources/0x004CCDF0_ResourceArray_CopyToNew.cpp
// FUNCTION: 0x004CCDF0
ResourceArray::Entry* ResourceArray::CopyToNew(Entry* first, Entry* last, Entry* dest)
{
    ResourceArray::Entry* start = dest;
    try {
        for (; first != last; ++first) {
            Entry* cur = dest;
            new (cur) Entry(*first);
            ++dest;
        }
    } catch (...) {
        while (start != dest) {
            start->~Entry();
            ++start;
        }
        throw;
    }
    return dest;
}

// From src/Resources/0x004CF010_ECResMan_DirectorySource_Find.cpp
// FUNCTION: 0x004CF010
void* ECResMan::DirectorySource::Find(void* name)
{
    ECBase::ECString s;
    ECBase::ECString* keyp;
    ((ECBase::ECString*)name)->ToLowerAscii(s);
    keyp = &s;
    void** slot = (void**)map20.Find(&keyp);
    void* result = *slot;
    if (result != 0 && *((unsigned char*)result + 0x3a) != 0) {
        result = 0;
    }
    return result;
}
