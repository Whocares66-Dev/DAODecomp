#include <windows.h>
#include "Multithreading/Mutex.h"
#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "ECResMan/ReadRequest.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResourceSource.h"

// (ReadRequest included below)
namespace ECResMan {


class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    virtual bool Empty(bool a, bool b);
    virtual void vf24();
    virtual void vf28();

    char sourcePadding[0x2c];
    void* file;
    int pad2[(0xd0 - 0xbc) / 4];
};

class RIMSource : public ErfSource, public Multithreading::Task {
public:
    virtual ~RIMSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();
    virtual int Execute(float dt);

    bool StartLoad(bool noPendingUser, void* continuationTask, void* continuationStatus);

    int unkE8[8];
    unsigned int unpackedSize;
    unsigned short unk10C;
    unsigned char unk10E;
    unsigned char unk10F;
    unsigned char unk110;
    unsigned char unk111;
    int unk114;
    int unk118;
};
}

namespace ResourceArray {
struct Entry {
        ECBase::ECString name;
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
    };
void Fill(Entry* first, Entry* last, Entry* src);
}

namespace ECResMan {
class DirectorySource : public ResourceSource {
public:
    virtual bool Remove(void* name);
    virtual ~DirectorySource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(NameList* out, String* type, unsigned char loaded, unsigned int without);
    virtual int GetSortRank();
    void ReleaseChildren();
    int unk8C;
    ResourceSource* child90;
    std::vector<ECBase::ECString> list94;
    ECBase::ECString folder;
};
}

// From src/Resources/0x004CC5A0_ECResMan_RIMSource_StartLoad.cpp
// FUNCTION: 0x004CC5A0
bool ECResMan::RIMSource::StartLoad(bool noPendingUser, void* continuationTask, void* continuationStatus)
{
    AddReference();
    unk10E = 1;
    index = 3;
    if (!noPendingUser) {
        int n = unk4;
        unk4 = n + 1;
    }
    unkE8[3] = (int)continuationTask;
    unkE8[4] = (int)continuationStatus;
    if (unk8 == 0) {
        unk8 = (Multithreading::Task*)new ReadRequest(0);
        unk110 = 1;
    }
    Multithreading::Task* waiter = this;
    return ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask(waiter, unk8);
}

// From src/Resources/0x004CC920_ResourceArray_Fill.cpp
// FUNCTION: 0x004CC920
void ResourceArray::Fill(Entry* first, Entry* last, Entry* src)
{
    for (; first != last; first = first + 1) {
        first->name = src->name;
        first->unk1C = src->unk1C;
        first->unk20 = src->unk20;
        first->unk24 = src->unk24;
        first->unk28 = src->unk28;
        first->unk2C = src->unk2C;
        first->unk30 = src->unk30;
        first->unk34 = src->unk34;
        first->unk38 = src->unk38;
        first->unk3A = src->unk3A;
        first->unk3B = src->unk3B;
        first->unk3C = src->unk3C;
        first->unk3D = src->unk3D;
    }
}

// From src/Resources/0x004CF110_ECResMan_DirectorySource_DirectorySource.cpp
// FUNCTION: 0x004CF110
ECResMan::DirectorySource::~DirectorySource()
{
    ReleaseChildren();
    if (child90 != 0) {
        delete child90;
        child90 = 0;
    }
}
