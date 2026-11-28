#include <process.h>
class GMutex
{
  public:
    void Lock();
    void Unlock();
    char pad[0x1c];
};
class GWaitCondition
{
  public:
    void Notify();
};
class GThread
{
  public:
    virtual ~GThread();
    virtual void IsFinished();
    virtual void GetAcquireInterface();
    virtual int Run();
    virtual void vf10();
    virtual void Start();
    virtual void Exit(int);
};
void __fastcall FUN_00418B40(int *);
extern struct State
{
    int *unk0;
    GMutex mutex;
    GWaitCondition condition;
    void FUN_00972C50(GThread **);
} *DAT_00C1D3E4;
// FUNCTION: 0x00418E80
void GThread::Exit(int code)
{
    vf10();
    FUN_00418B40((int *)this);
    GThread *thread = this;
    State *registry = DAT_00C1D3E4;
    registry->mutex.Lock();
    registry->FUN_00972C50(&thread);
    if (!registry->unk0 || !*registry->unk0)
        registry->condition.Notify();
    registry->mutex.Unlock();
    _endthreadex(code);
}
