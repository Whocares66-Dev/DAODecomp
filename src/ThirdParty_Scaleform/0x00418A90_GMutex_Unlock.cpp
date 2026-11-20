class GMutex;
class GMutexImpl {
public:
    void Unlock(GMutex* mutex);
};
class GMutex {
public:
    int unk0[6];
    GMutexImpl* impl;
    void Unlock();
};
// FUNCTION: 0x00418A90
void GMutex::Unlock() {
    impl->Unlock(this);
}
