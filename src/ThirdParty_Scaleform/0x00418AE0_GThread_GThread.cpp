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
    GThread(unsigned int, int);
    virtual ~GThread() throw();
    virtual void IsSignaled();
    virtual void GetAcquireInterface();
    virtual int Run();
    virtual void vf10();
    virtual void Start();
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
// FUNCTION: 0x00418AE0
GThread::GThread(unsigned int a, int b) : GWaitable(true)
{
    InterlockedExchange(&unk18, 0);
    unk24 = 0;
    unk28 = 0;
    InterlockedExchange(&unk1C, 0);
    unk20 = a;
    unk30 = 0;
    unk34 = 0;
    unk2C = b;
}

