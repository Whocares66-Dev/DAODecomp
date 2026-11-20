class GMutex {
public:
    int unk0[7];
    void Lock();
    void Unlock();
};
class GWaitCondition {
public:
    void Wait(GMutex*, unsigned int);
};
class GEvent {
public:
    int unk0[6];
    volatile bool unk18;
    volatile bool unk19;
    GMutex mutex;
    GWaitCondition waitCondition;
    bool Wait(unsigned int);
};
// FUNCTION: 0x00416F50
bool GEvent::Wait(unsigned int timeout)
{
    mutex.Lock();
    if (timeout) {
        if (timeout != 0xffffffff) {
            if (!unk18) waitCondition.Wait(&mutex, timeout);
        } else {
            while (!unk18) waitCondition.Wait(&mutex, 0xffffffff);
        }
    }
    bool result = unk18;
    if (unk19) {
        unk19 = false;
        unk18 = false;
    }
    mutex.Unlock();
    return result;
}
