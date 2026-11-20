class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int unkC;
    virtual ~GRefCountBaseImpl() throw();
};
class GWaitable : public GRefCountBaseImpl {
public:
    class HandlerArray { public: void Release() throw(); };
    HandlerArray* handlers;
    virtual ~GWaitable() throw();
};
class GAcquireInterface {
public:
    ~GAcquireInterface() throw() {}
    virtual void vf00();
    virtual bool TryAcquire();
    virtual bool CanAcquire();
    virtual void TryAcquireCommit();
    virtual bool TryAcquireCancel();
    void FUN_004181B0();
};
class GMutex : public GWaitable, public GAcquireInterface {
public:
    GAcquireInterface* impl;
    virtual ~GMutex() throw();
    virtual bool IsSignaled() const;
    virtual GAcquireInterface* GetAcquireInterface();
    virtual void vf00();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCancel();
};
class GMemory { public: static void __stdcall Free(void* ptr); };
// FUNCTION: 0x004186D0
GMutex::~GMutex() throw() {
    GAcquireInterface* p = impl;
    if (p) {
        p->FUN_004181B0();
        GMemory::Free(p);
    }
}
