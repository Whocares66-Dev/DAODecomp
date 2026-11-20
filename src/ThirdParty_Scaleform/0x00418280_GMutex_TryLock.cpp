class GMutexImpl {
public:
    bool TryLock();
};
class GMutex {
public:
    int pad0[6];
    GMutexImpl* impl;
    bool TryLock();
};
// FUNCTION: 0x00418280
bool GMutex::TryLock() {
    return impl->TryLock();
}
