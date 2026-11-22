#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)
class GRefCountBaseBase { public: virtual ~GRefCountBaseBase(); };
template<class T> class GRefCountBase : public GRefCountBaseBase {};
class GWaitable : public GRefCountBase<GWaitable> {
public:
    virtual void IsSignaled();
    virtual void GetAcquireInterface();
    virtual ~GWaitable() throw();
    int pad[4];
};
class GThread : public GWaitable, public GAcquireInterface {
public:
    virtual int Run();
    virtual void vf10();
    virtual void Start();
    virtual void Exit();
    virtual void Sleep();
    virtual void MSleep();
    virtual ~GThread() throw();
    virtual void IsFinished();
    virtual void GetAcquireInterface();
    virtual bool TryAcquire();
    virtual bool CanAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    int pad[3];
    HANDLE unk24;
};
void __fastcall FUN_00418630(char* object);

// FUNCTION: 0x00418730
GThread::~GThread()
{
    FUN_00418630((char*)this);
    unk24 = 0;
}

