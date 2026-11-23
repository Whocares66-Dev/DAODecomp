#include "../../include/ECResMan/ReadRequestTask.h"

// ReadRequestTask already supplies this unit's string type; FileAccess's string overloads are unused.
#define std FileAccessLibrary
#include "ECFileAccess/FileAccess.h"
#undef std

extern int DAT_00AF0444;

extern int DAT_00AF0458;

extern unsigned char DAT_00AF0460;

void* operator_new(unsigned int size);

void operator_delete(void* p);

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
}

namespace ECMemory {
void __cdecl PopPoolId(unsigned int id) throw();
}

namespace ECMemory {
class PoolGuard { public: unsigned int id; PoolGuard(const unsigned int& n):id(n) { PushPoolId(id); } ~PoolGuard() throw() { PopPoolId(id); } };
}

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace ECResMan {
struct ReadState {
    ReadRequestTask* req;
    int status;
    Multithreading::Mutex mutex;
};
}

namespace Stub {
int __cdecl ReturnMaxInt();
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId(void);
}

#define pad1C name
#define unk1C name.unk1C
#define buffer name.buffer
#define unk28 name.unk28
#define unk2C name.unk2C
#define unk30 name.unk30

// From src/Resources/0x004E9B20_ECResMan_ReadRequestTask_ReadRequestTask.cpp
// FUNCTION: 0x004E9B20
ECResMan::ReadRequestTask::ReadRequestTask() : Multithreading::Task(3)
{
    unk18 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 2;
}

// From src/Resources/0x004E9B90_ECResMan_ReadRequestTask_ReadRequestTask.cpp
// FUNCTION: 0x004E9B90
ECResMan::ReadRequestTask::~ReadRequestTask()
{
}

// From src/Resources/0x004E9BF0_ECResMan_ReadRequestTask_Init.cpp
// FUNCTION: 0x004E9BF0
void ECResMan::ReadRequestTask::Init(void* file, int a1, int a2, int a3, unsigned int a4, unsigned int a5)
{
    unk18 = file;
    unk38 = a3;
    unk3C = a4;
    unk40 = a5;
    unk44 = a2;
    unk4 = a1;
}

// From src/Resources/0x004E9C20_ECResMan_ReadRequestTask_InitWithPath.cpp
// FUNCTION: 0x004E9C20
void ECResMan::ReadRequestTask::InitWithPath(void* path, int a1, int a2, int a3, unsigned int a4, unsigned int a5)
{
    unk18 = 0;
    ((std::wstring*)&pad1C)->operator=(path);
    unk38 = a3;
    unk3C = a4;
    unk40 = a5;
    unk44 = a2;
    unk4 = a1;
}

// From src/Resources/0x004E9E20_ECResMan_ReadRequestTask_Execute.cpp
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
            if (f->handle != INVALID_HANDLE_VALUE) {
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

// From src/Resources/0x004EA310_ECResMan_ReadRequestTask_CreateForFile.cpp
// FUNCTION: 0x004EA310
void* ECResMan::ReadRequestTask::CreateForFile(void* file, int a, int b, int c)
{
    ReadRequestTask* self = (ReadRequestTask*)s_taskPool.NewReadRequestTask();
    if (self != 0) {
        self->Init(file, a, b, c, ECMemory::GetCurrentPoolId(), Stub::ReturnMaxInt());
    }
    return self;
}

// From src/Resources/0x004EA350_ECResMan_ReadRequestTask_CreateForPath.cpp
// FUNCTION: 0x004EA350
void* __cdecl ECResMan::ReadRequestTask::CreateForPath(void* path, int a, int b, int c)
{
    ReadRequestTask* task = s_taskPool.NewReadRequestTask();
    if (task != 0) {
        task->InitWithPath(path, a, b, c, ECMemory::GetCurrentPoolId(), Stub::ReturnMaxInt());
    }
    return task;
}

