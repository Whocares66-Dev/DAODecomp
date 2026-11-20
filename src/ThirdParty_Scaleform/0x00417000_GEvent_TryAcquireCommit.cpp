class GMutex {
public:
    void Lock();
    void Unlock();
};

class GEvent {
public:
    int unk0;
    volatile bool unk4;
    volatile bool unk5;
    unsigned short pad6;
    GMutex mutex;
    bool TryAcquireCommit();
};

// FUNCTION: 0x00417000
bool GEvent::TryAcquireCommit()
{
    mutex.Lock();
    if (unk5) {
        unk5 = false;
        unk4 = false;
    }
    mutex.Unlock();
    return true;
}
