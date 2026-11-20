class GMutex {
public:
    int pad[7];
    void Lock();
    void Unlock();
};

class GWaitCondition {
public:
    void Wait(GMutex* mutex, int timeout);
};

class GSemaphore {
public:
    int pad0[6];
    int count;
    int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    int operator++(int);
};

// FUNCTION: 0x00417130
int GSemaphore::operator++(int) {
    mutex.Lock();
    while (unk1C >= count)
        condition.Wait(&mutex, -1);
    ++unk1C;
    int result = unk1C;
    mutex.Unlock();
    return result;
}
