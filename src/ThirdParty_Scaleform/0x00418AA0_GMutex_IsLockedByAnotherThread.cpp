class GMutex;
class GMutexImpl {
public:
    bool IsLockedByAnotherThread(GMutex* mutex);
};
class GMutex {
public:
    int unk0[6];
    GMutexImpl* impl;
    bool IsLockedByAnotherThread();
};
// FUNCTION: 0x00418AA0
bool GMutex::IsLockedByAnotherThread() {
    return impl->IsLockedByAnotherThread(this);
}
