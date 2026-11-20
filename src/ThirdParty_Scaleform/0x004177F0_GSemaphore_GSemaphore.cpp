// Candidate for 0x004177F0 GSemaphore::GSemaphore(int, bool). Check: python tools/daocheck.py <this file>

class GRefCountBaseGWaitable { public: int unk4, unk8, unkC; virtual ~GRefCountBaseGWaitable() throw(); };
class GWaitable : public GRefCountBaseGWaitable {
public:
    GWaitable(bool flag) throw();
    virtual bool IsSignaled();
    virtual void* GetAcquireInterface();
    void* handlers;
    virtual ~GWaitable() throw();
};
class GAcquireInterface { public: virtual ~GAcquireInterface() throw() {}; virtual bool CanAcquire(); virtual bool TryAcquire(); virtual void TryAcquireCommit(); virtual void TryAcquireCancel(); };
class GMutex { public: GMutex(bool a, bool b) throw(); int pad[7]; };
class GWaitCondition { public: GWaitCondition() throw(); int pad; };
class GSemaphore : public GWaitable, public GAcquireInterface {
public:
    GSemaphore(int initialCount, bool flag);
    int count;
    int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    virtual ~GSemaphore();
    virtual bool IsSignaled();
    virtual void* GetAcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual void Reserved();
    virtual void TryAcquireCancel();
};

// FUNCTION: 0x004177F0
GSemaphore::GSemaphore(int initialCount, bool flag) : GWaitable(flag), mutex(true, false) {
    count = initialCount;
    unk1C = 0;
}
