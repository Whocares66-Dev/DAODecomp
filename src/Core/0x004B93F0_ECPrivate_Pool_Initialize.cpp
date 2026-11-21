#include <stddef.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {


class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class Stub {
public:
    void NoOp_4(int);
};

wchar_t * __cdecl wcsncpy(wchar_t *dst, const wchar_t *src, size_t count);

namespace ECPrivate {
class Pool {
public:
    virtual ~Pool();
    virtual bool FormatArena();
    virtual void Reset();
    virtual void WalkBlocks();
    virtual void* Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void* Reallocate(void* ptr, unsigned int newSize);
    virtual void Free(void* ptr);
    virtual void* TakeFreeBlock(int size);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual void AddFreeBlock(void* block);
    virtual void RemoveFreeBlock(void* block);
    virtual unsigned int GetLargestFreeBlock();
    virtual float GetFragmentation();
    virtual unsigned int GetUsedBytes();
    virtual unsigned int GetFreeBytes();
    virtual bool ContainsAddress(void* ptr);
    virtual void vf40();
    virtual void AccumulateUsedByTag(unsigned int* totals);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(int a, int b, int c, int d);
    virtual void DestroySubPool(unsigned int id);
    unsigned int freeLists[20];
    wchar_t name[64];
    int id;
    void* arena;
    void* firstBlock;
    unsigned int arenaSize;
    unsigned int usableSize;
    unsigned int alignShift;
    unsigned int granule;
    int unkF0;
    unsigned int unkF4;
    int unkF8;
    unsigned char unkFC;
    unsigned char unkFD;
    char pad1[2];
    Multithreading::Mutex mutex;

    bool Initialize(int id, const wchar_t* name, void* a, unsigned int size, unsigned int c, unsigned int d);
};
}

// FUNCTION: 0x004B93F0
bool ECPrivate::Pool::Initialize(int id, const wchar_t* name, void* a, unsigned int size, unsigned int c, unsigned int d)
{
    if (name == 0 || a == 0 || size == 0 || id == -1) {
        return false;
    }
    ((Stub*)&mutex)->NoOp_4(1);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    wcsncpy(this->name, name, 0x3f);
    arena = a;
    alignShift = c;
    unkF4 = d;
    this->name[0x3f] = L'\0';
    this->id = id;
    arenaSize = size;
    FormatArena();
    return true;
}
