#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)
class GWaitable {
public:
    int unk4[4];
    virtual ~GWaitable();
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
    virtual bool CanAcquire();
    virtual bool TryAcquireCommit();
};

// FUNCTION: 0x00417760
GEvent::~GEvent()
{
}
