class GWaitable {
public:
    virtual ~GWaitable() {}
    int pad[4];
    GWaitable(int);
    bool AddWaitHandler(void (*)(void*), void*) throw();
};
class GAcquireInterface { public: virtual ~GAcquireInterface() {} };
class GSemaphoreWaitableIncrement : public GWaitable, public GAcquireInterface {
public:
    virtual ~GSemaphoreWaitableIncrement() {}
    GWaitable* waitable;
    int value;
    GSemaphoreWaitableIncrement(GWaitable* p, int v);
};
void FUN_004176A0(void*);
// Registers a wait handler on the supplied waitable with this increment as context.
// FUNCTION: 0x004179D0
GSemaphoreWaitableIncrement::GSemaphoreWaitableIncrement(GWaitable* p, int v) : GWaitable(1), waitable(p), value(v) {
    p->AddWaitHandler(FUN_004176A0, this);
}


