class GMutex {
public:
    int pad[7];
    void Lock();
    void Unlock();
};

class GWaitCondition {
public:
    void Wait(GMutex* mutex, unsigned timeout);
};

class GEvent {
public:
    int pad0[28];
    int unk70;
    unsigned unk74;
    int pad78[2];
    GMutex mutex;
    GWaitCondition condition;
    void Wait(unsigned param);
};

// FUNCTION: 0x00917320
void GEvent::Wait(unsigned param)
{
    int threshold = 1;
    if (!(unk70 > threshold) && !(unk74 > param)) {
        mutex.Lock();
        while (!(unk70 > threshold) && !(unk74 > param))
            condition.Wait(&mutex, 0xffffffff);
        mutex.Unlock();
    }
}
