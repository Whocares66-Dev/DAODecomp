#include <windows.h>
#include "Multithreading/Mutex.h"
#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)

// Isolate the legacy standard-library declarations in this header.
namespace ThreadDeclarations {
namespace Multithreading { using ::Multithreading::Mutex; }
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
}
namespace Multithreading {
using ThreadDeclarations::Multithreading::Task;
using ThreadDeclarations::Multithreading::ThreadManager;
}
namespace RequestDeclarations {
#include "ECResMan/ReadRequest.h"  // verified class header (tools/adopt.py)
}
namespace ECResMan {
using RequestDeclarations::ECResMan::ReadRequest;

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

    int taskPadding[2];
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
