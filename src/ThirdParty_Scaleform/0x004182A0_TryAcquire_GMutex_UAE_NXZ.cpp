class GMutexImpl {
public:
    bool TryLock();
};
class GMutex {
public:
    virtual bool TryAcquire();
};
// FUNCTION: 0x004182A0
bool GMutex::TryAcquire() {
    return ((GMutexImpl*)((char*)this - 0x14))->TryLock();
}
