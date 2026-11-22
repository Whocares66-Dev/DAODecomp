#pragma once
#include <windows.h>
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    void operator=(void* other);
    int unk1C;
    void* buffer;
    int unk24;
    int unk28;
    int unk2C;
    unsigned int unk30;
    int unk34;
};
}
namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    virtual ~FileAccess();
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    DWORD Read(void* buf, unsigned int size, unsigned int count);
    int handle;
    int pad8[0x10];
};
}
namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
    ~Mutex();
};
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};
}
namespace ECResMan {
class ReadRequestTask;
struct ReadState;
class TaskPool {
public:
    void Release(void* taskRef);
    ReadRequestTask* NewReadRequestTask();
};
class ReadRequestTask : public Multithreading::Task {
public:
    ReadRequestTask();
    virtual ~ReadRequestTask();
    virtual int Execute(float param_1);
    void Init(void* file, int a1, int a2, int a3, unsigned int a4, unsigned int a5);
    void InitWithPath(void* path, int a1, int a2, int a3, unsigned int a4, unsigned int a5);
    static TaskPool s_taskPool;
    __forceinline void ReleaseSelf() { ReadRequestTask* self = this; s_taskPool.Release(&self); }
    static void* CreateForFile(void* file, int a, int b, int c);
    static void* __cdecl CreateForPath(void* path, int a, int b, int c);
    int unk4;
    ReadState* state;
    int pad0C[3];
    union { void* unk18; ECFileAccess::FileAccess* file; };
    std::wstring name;
    union { int unk38; Multithreading::Task* waiter; };
    union { unsigned int unk3C; unsigned int poolId; };
    unsigned int unk40;
    int unk44;
};
}
