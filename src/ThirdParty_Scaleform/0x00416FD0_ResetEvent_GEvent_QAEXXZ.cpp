// Candidate for 0x00416FD0 ?ResetEvent@GEvent@@QAEXXZ.

class GMutex {
public:
    int unk0[5];
    void Lock();
    void Unlock();
};

class GEvent {
public:
    int unk0[6];
    volatile bool unk18;
    volatile bool unk19;
    GMutex mutex;
    void ResetEvent();
};

// FUNCTION: 0x00416FD0
void GEvent::ResetEvent()
{
    mutex.Lock();
    unk18 = 0;
    unk19 = 0;
    mutex.Unlock();
}
