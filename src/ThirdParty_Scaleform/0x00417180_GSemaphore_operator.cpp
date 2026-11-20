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
    int operator+=(int value);
};

// FUNCTION: 0x00417180
int GSemaphore::operator+=(int value) {
    mutex.Lock();
    while (unk1C + value > count)
        condition.Wait(&mutex, -1);
    unk1C += value;
    int result = unk1C;
    mutex.Unlock();
    return result;
}
