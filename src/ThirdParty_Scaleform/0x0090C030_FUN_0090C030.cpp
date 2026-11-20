// Candidate for 0x0090C030 FUN_0090C030. Check: python tools/daocheck.py <this file>

// Locks this weak-lib entry, and if it points at another entry, takes its resource
// into the argument, releases it, and unlocks.

class GFxResource {
public:
    void Release();
};

class GLock {
public:
    void Lock();
    void Unlock();
    void FUN_0090B720(GFxResource** out);
};

class GFxResourceWeakLib {
public:
    char pad0[0x10];
    GFxResourceWeakLib* target;   // +0x10
    GLock lock;                   // +0x14

    void FUN_0090C030(GFxResource* res);
};

// FUNCTION: 0x0090C030
void GFxResourceWeakLib::FUN_0090C030(GFxResource* res)
{
    lock.Lock();
    if (target != 0) {
        target->lock.FUN_0090B720(&res);
        res->Release();
    }
    lock.Unlock();
}
