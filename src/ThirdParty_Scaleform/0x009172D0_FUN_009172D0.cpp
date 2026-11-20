class GMutex { public: char pad[0x1c]; void Lock(); void Unlock(); };
class GWaitCondition { public: void Wait(GMutex* mutex, int timeout); };
class Waiter {
public:
    int pad0[0x1c];
    int value70;
    int value74;
    int pad78[2];
    GMutex mutex;
    GWaitCondition condition;
    void FUN_009172D0();
};

// Waits until the value at +0x70 exceeds one while holding the mutex.
// FUNCTION: 0x009172D0
void Waiter::FUN_009172D0() {
    int threshold = 1;
    if (value70 > threshold) return;
    mutex.Lock();
    if (value70 <= threshold) {
        do {
            condition.Wait(&mutex, -1);
        } while (value70 <= threshold);
    }
    mutex.Unlock();
}
