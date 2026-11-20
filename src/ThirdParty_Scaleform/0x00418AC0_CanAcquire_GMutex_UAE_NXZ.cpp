class GMutex {
public:
    bool IsLockedByAnotherThread();
    virtual bool CanAcquire();
};
// FUNCTION: 0x00418AC0
bool GMutex::CanAcquire() {
    bool locked = ((GMutex*)((char*)this - 0x14))->IsLockedByAnotherThread();
    return !locked;
}
