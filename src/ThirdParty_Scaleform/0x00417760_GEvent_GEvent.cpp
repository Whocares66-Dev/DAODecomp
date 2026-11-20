class GWaitable {
public:
    int unk4[4];
    virtual ~GWaitable();
};

class GAcquireInterface {
public:
    virtual ~GAcquireInterface() {}
    virtual bool TryAcquire();
    virtual bool TryAcquire(int);
    virtual bool TryAcquireCommit();
    virtual void TryAcquireCancel();
};

class GMutex {
public:
    int unk0[6];
    virtual ~GMutex() throw();
};

class GWaitCondition {
public:
    int unk0[2];
    virtual ~GWaitCondition() throw();
};

class GEvent : public GWaitable, public GAcquireInterface {
public:
    int pad18[1];
    GMutex mutex;
    GWaitCondition waitCondition;
    virtual ~GEvent();
    virtual bool TryAcquire();
    virtual bool TryAcquire(int);
    virtual bool TryAcquireCommit();
};

// FUNCTION: 0x00417760
GEvent::~GEvent()
{
}
