struct GMutexImpl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Acquire();
};

struct GMutexHolder {
    char pad[0x14];
    GMutexImpl impl;
};

struct GMutex_AreadyLockedAcquireInterface {
    GMutexHolder* mutex;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

// FUNCTION: 0x00418140
void GMutex_AreadyLockedAcquireInterface::v3()
{
    mutex->impl.Acquire();
}
