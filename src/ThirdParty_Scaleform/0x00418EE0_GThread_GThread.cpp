#include <windows.h>
class GRefCountBaseBase { public: virtual ~GRefCountBaseBase(); };
template<class T> class GRefCountBase : public GRefCountBaseBase {};
class GWaitable : public GRefCountBase<GWaitable> {
public:
    GWaitable(bool);
    virtual ~GWaitable() throw();
    virtual void IsSignaled();
    virtual void GetAcquireInterface();
    int pad[4];
};
class GAcquireInterface {
public:
    virtual void vf00();
    virtual void TryAcquire();
    virtual void TryAcquire(int);
    virtual void TryAcquireCommit();
    virtual void TryAcquireCancel();
};
class GThread : public GWaitable, public GAcquireInterface {
public:
    enum ThreadState { State0, State1, State2 };
    GThread(int (__cdecl *)(GThread*, void*), void*, unsigned int, int, ThreadState);
    virtual ~GThread() throw();
    virtual void IsSignaled();
    virtual void GetAcquireInterface();
    virtual int Run();
    virtual void vf10();
    virtual void Start(ThreadState) throw();
    virtual void Exit();
    virtual void Sleep();
    virtual void MSleep();
    virtual void vf00();
    virtual void TryAcquire();
    virtual void TryAcquire(int);
    volatile LONG unk18, unk1C;
    unsigned int unk20;
    HANDLE unk24;
    int unk28, unk2C;
    int (__cdecl *unk30)(GThread*, void*);
    void* unk34;
};
// FUNCTION: 0x00418EE0
GThread::GThread(int (__cdecl *func)(GThread*, void*), void* arg, unsigned int size, int priority, ThreadState state) : GWaitable(true)
{
    InterlockedExchange(&unk18, 0);
    unk24 = 0;
    unk28 = 0;
    InterlockedExchange(&unk1C, 0);
    unk20 = size;
    unk2C = priority;
    unk30 = func;
    unk34 = arg;
    if (state) GThread::Start(state);
}


