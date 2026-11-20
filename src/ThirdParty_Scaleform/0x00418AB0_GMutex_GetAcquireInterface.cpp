class GAcquireInterface;
class GMutex;
class GMutexImpl {
public:
    GAcquireInterface* FUN_00418A50(GMutex* mutex);
};
class GMutex {
public:
    int unk0[6];
    GMutexImpl* impl;
    GAcquireInterface* GetAcquireInterface();
};

// Returns the acquire interface of the mutex implementation, passing this mutex to it.
// FUNCTION: 0x00418AB0
GAcquireInterface* GMutex::GetAcquireInterface()
{
    return impl->FUN_00418A50(this);
}
