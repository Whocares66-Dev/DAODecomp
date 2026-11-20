class GRefCountBaseBase { public: virtual ~GRefCountBaseBase(); };
template<class T> class GRefCountBase : public GRefCountBaseBase {};
class GWaitable : public GRefCountBase<GWaitable> {
public:
    virtual void IsSignaled();
    virtual void GetAcquireInterface();
    virtual ~GWaitable() throw();
    int pad[4];
};
class GAcquireInterface {
public:
    virtual ~GAcquireInterface() throw() {}
    virtual void vf00();
    virtual void TryAcquire();
    virtual void TryAcquire(int);
    virtual void TryAcquireCommit();
    virtual void TryAcquireCancel();
    int pad[3];
    int unk24;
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
    virtual void vf00();
    virtual void TryAcquire();
    virtual void TryAcquire(int);
    virtual void TryAcquireCancel();
};
void __fastcall FUN_00418630(char* object);

// FUNCTION: 0x00418730
GThread::~GThread()
{
    FUN_00418630((char*)this);
    unk24 = 0;
}
