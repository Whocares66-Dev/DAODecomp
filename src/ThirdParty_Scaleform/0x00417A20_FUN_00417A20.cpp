class GRefCountBaseImpl {
public:
    int unk4, unk8, unkC;
    virtual ~GRefCountBaseImpl() throw();
};
class GWaitable : public GRefCountBaseImpl {
public:
    void* handlers;
    virtual ~GWaitable() throw();
    void RemoveWaitHandler(void (*handler)(void*), void* data);
};
class GAcquireInterface {
public:
    virtual ~GAcquireInterface() throw() {}
};
void FUN_004176A0(void*);
class GSemaphoreWaitableIncrement : public GWaitable, public GAcquireInterface {
public:
    GWaitable* unk18;
    virtual ~GSemaphoreWaitableIncrement() throw();
};
// Removes the wait handler before destroying the base classes.
// FUNCTION: 0x00417A20
GSemaphoreWaitableIncrement::~GSemaphoreWaitableIncrement() {
    unk18->RemoveWaitHandler(FUN_004176A0, this);
}

