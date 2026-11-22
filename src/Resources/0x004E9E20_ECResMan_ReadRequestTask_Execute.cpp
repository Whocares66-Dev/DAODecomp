#include <windows.h>

extern int DAT_00AF0444;
extern int DAT_00AF0458;
extern unsigned char DAT_00AF0460;

void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
class PoolGuard { public: unsigned int id; PoolGuard(const unsigned int& n):id(n) { PushPoolId(id); } ~PoolGuard() throw() { PopPoolId(id); } };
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

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace ECResMan {
class ReadRequestTask;

class TaskPool {
public:
    void Release(void* taskRef);
};

struct ReadState {
    ReadRequestTask* req;
    int status;
    Multithreading::Mutex mutex;
};

class ReadRequestTask : public Multithreading::Task {
public:
    virtual ~ReadRequestTask();
    virtual int Execute(float param_1);
    int pad4;
    ReadState* state;          // +8
    int pad0C[3];
    ECFileAccess::FileAccess* file;  // +0x18
    int unk1C;                 // +0x1C path
    void* buffer;              // +0x20
    int unk24;
    int unk28;                 // +0x28 seek position
    int unk2C;                 // +0x2C read size
    unsigned int unk30;                 // +0x30 flag
    int unk34;
    Multithreading::Task* waiter;  // +0x38
    unsigned int poolId;       // +0x3C
    unsigned int unk40;
    int unk44;                 // +0x44 hint
    static TaskPool s_taskPool;
    __forceinline void ReleaseSelf() { ReadRequestTask* self = this; s_taskPool.Release(&self); }
};
}

// FUNCTION: 0x004E9E20
int ECResMan::ReadRequestTask::Execute(float param_1)
{
    ECMemory::PoolGuard guard(this->poolId);
    if (this->state == 0) {
        return 5;
    }
    ECFileAccess::FileAccess* f = this->file;
    this->state->mutex.Lock(-1);
    ReadState* st = this->state;
    int status = st->status;
    if (status != 4) {
        ReadRequestTask* r;
        status = 5;
        r = st->req;
        if (f == 0 && this->unk30 > 0) {
            f = new ECFileAccess::FileAccess((void*)&this->unk1C, DAT_00AF0444, DAT_00AF0458, this->unk44);
        }
        if (f != 0) {
            if (f->handle != -1) {
                if (f->Seek((unsigned char)DAT_00AF0460, r->unk28, 0) != 0xffffffff) {
                    unsigned int size = r->unk2C;
                    void* buf = operator_new(size);
                    r->buffer = buf;
                    if (buf != 0) {
                        if (f->Read(buf, size, 1) == size) status = 3;
                    }
                }
            }
        }
    }
    if (f != 0 && this->file == 0) delete f;
    this->state->status = status;
    this->state->mutex.Unlock();
    if (status == 4) {
        ReadState* s = this->state;
        if (s != 0) {
            s->mutex.~Mutex();
            operator_delete(s);
        }
    }
    if (this->waiter != 0 && status == 3) {
        Multithreading::ThreadManager::Get()->QueueTask(this->waiter, 0);
    }
    ReleaseSelf();
    return status;
}




