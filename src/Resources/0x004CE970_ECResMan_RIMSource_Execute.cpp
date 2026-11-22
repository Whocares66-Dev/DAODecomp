#include "ECResMan/ResourceSource.h"
#include "ECMemory/PoolScope.h"  // verified class header (tools/adopt.py)

void operator_delete(void*);
inline void __cdecl operator delete[](void* p) { operator_delete(p); }
namespace ECMemory {
void __cdecl PushPoolId(unsigned int);
void __cdecl PopPoolId(unsigned int) throw();
inline PoolScope::~PoolScope() { PopPoolId(poolId); }
__forceinline int BeginPool(PoolScope& scope, const unsigned int& id) { scope.poolId = id; PushPoolId(scope.poolId); return scope.poolId; }
}
namespace Multithreading {
class TaskData {
public:
    int unk0;
    int state;
    Mutex mutex;
};
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float) = 0;
    virtual void* RemoveFromQueue(void*);
    virtual int GetStageCount();
    int unk4;
    TaskData* task;
    int unkC;
    unsigned int unk10;
    int unk14;
};
}
namespace ECResMan {
class ResMan { public: void NotifySourceListeners(int, void*); };
ResMan* Manager();
class ErfSource : public ResourceSource {
public:
    int pad[(0xd0-0x8c)/4];
};
struct RIMSource_data {
    void* ptrE8;
    void* ptrEC;
    std::wstring* wstrArr;
    Multithreading::Task* objF4;
    int* ptrF8;
    int padFC[3];
    unsigned int unpackedSize;
    unsigned char unk10C, unk10D, unk10E, unk10F, unk110, unk111;
};
class RIMSource : public ErfSource, public Multithreading::Task {
public:
    virtual int Execute(float);
    bool TryBeginRun(unsigned int*);
    void EndRun();
    int GetLoadPhase();
    void SetLoadPhase(int);
    void SetManagerState(int);
    bool ReadBlock();
    bool Inflate();
    bool AttachBlock();
    bool FinishLoad();
    RIMSource_data data;
};
}
// FUNCTION: 0x004CE970
int ECResMan::RIMSource::Execute(float dt)
{
    Multithreading::Task* t = (Multithreading::Task*)((char*)this + 0xd0);
    volatile unsigned int status;
    {
    ECMemory::PoolScope scope = { ECMemory::BeginPool(scope, t->unk10) };
    status = 0;
    RIMSource* s = this;
    RIMSource_data* data = (RIMSource_data*)(t + 1);
    if (!s->TryBeginRun((unsigned int*)&status)) {
        s->EndRun();
        goto early;
    }
    unsigned int result;
    if (s->Lock(false)) {
        if (s->GetLoadPhase() == 0) {
            const unsigned char rb = s->ReadBlock();
            s->SetLoadPhase((rb == 0) ? 3 : 1);
        }
        if (data->unk10E && t->unkC == 3 && s->GetLoadPhase() == 1) {
            t->unkC = 7;
        } else if (s->GetLoadPhase() == 1) {
            bool ok = s->Inflate();
            if (ok) ok = s->AttachBlock();
            if (ok) ok = s->FinishLoad();
            s->SetLoadPhase(ok ? 2 : 3);
        }
        int phase = s->GetLoadPhase();
        if (phase == 2) {
            result = 3;
            s->SetManagerState(2);
            goto cleanupBuffer;
        } else if (phase == 3) {
            result = 5;
            s->SetManagerState(3);
            if (!data->objF4) goto cleanupBuffer;
            if (data->unk10C & 0x10) {
                s->FinishLoad();
                goto cleanupBuffer;
            }
            goto cleanupRest;
        } else {
            result = status;
            if (result != 2) goto cleanupBuffer;
            goto notifyTask;
        }
cleanupBuffer:
        if (data->unk10C & 0x10) {
            operator_delete(data->ptrE8);
            data->ptrE8 = 0;
        }
cleanupRest:
        delete[] data->wstrArr;
        data->wstrArr = 0;
        if (data->objF4) data->objF4 = 0;
        if (data->ptrF8) { data->ptrF8[1] = 4; data->ptrF8 = 0; }
notifyTask:
        if (t->task) {
            t->task->mutex.Lock(-1);
            if (data->unk111 == 1) t->task->state = result;
            Multithreading::Mutex* mutex = &t->task->mutex;
            data->unk10F = 0;
            mutex->Unlock();
        }
        s->EndRun();
        s->Unlock();
    } else {
        result = status;
    }
    if (result == 3) Manager()->NotifySourceListeners(1, s);
    return result;
    }
early:
    return status;
}

