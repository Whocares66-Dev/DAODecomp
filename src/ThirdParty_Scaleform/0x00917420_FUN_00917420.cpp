class GMutex {
public:
    void Lock();
    void Unlock();
};

class GWaitCondition {
public:
    void Wait(GMutex* mutex, int timeout);
};

class FUN_00917420_this {
public:
    int pad0[27];
    volatile int state;
    GMutex mutex;
    int pad74[6];
    GWaitCondition condition;

    bool FUN_00917420(unsigned int mask);
};

// Waits until the state reaches 3 or the requested mask becomes active.
// FUNCTION: 0x00917420
bool FUN_00917420_this::FUN_00917420(unsigned int mask) {
    mutex.Lock();
    while ((state & 0xf) < 3 && (mask & state) == 0) {
        condition.Wait(&mutex, -1);
    }
    bool result = (mask & state) != 0;
    mutex.Unlock();
    return result;
}
