class GRefCountBaseGWaitable { public: int unk4, unk8, unkC; virtual ~GRefCountBaseGWaitable() throw(); };
class GWaitable : public GRefCountBaseGWaitable {
public:
    virtual bool IsSignaled();
    virtual void* GetAcquireInterface();
    void* handlers;
    virtual ~GWaitable() throw();
};
class GAcquireInterface { public: virtual ~GAcquireInterface() throw() {}; virtual bool CanAcquire(); virtual bool TryAcquire(); virtual void TryAcquireCommit(); virtual void TryAcquireCancel(); };
class GMutex { public: ~GMutex() throw(); };
class GWaitCondition { public: ~GWaitCondition() throw(); };
class GSemaphore : public GWaitable, public GAcquireInterface {
public:
    
    int mutexStorage[6];
    int pad1[1];
    int conditionStorage[1];
    virtual ~GSemaphore();
    virtual bool IsSignaled();
    virtual void* GetAcquireInterface();
    virtual bool CanAcquire();
    void* handlers;
    virtual bool TryAcquire();
    virtual void Reserved();
    virtual void TryAcquireCancel();
};
// FUNCTION: 0x00417840
GSemaphore::~GSemaphore() {
    ((GWaitCondition*)((char*)this + 0x3c))->~GWaitCondition();
    ((GMutex*)((char*)this + 0x20))->~GMutex();
}
