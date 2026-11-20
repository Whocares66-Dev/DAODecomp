class GMutex {
public:
    void Unlock();
    virtual bool TryAcquireCancel();
};
// FUNCTION: 0x00418AD0
bool GMutex::TryAcquireCancel() {
    ((GMutex*)((char*)this - 0x14))->Unlock();
    return true;
}
