struct GMutex { void Lock(); void Unlock(); };
struct GWaitCondition { void Wait(GMutex*, int); };
int* __fastcall FUN_004186A0(volatile int** value);

struct Waiter {
    volatile int* value;
    GMutex mutex;
    char pad[0x1b];
    GWaitCondition condition;
    void Run();
};

// FUNCTION: 0x00418BD0
void Waiter::Run() {
    mutex.Lock();
    while (FUN_004186A0(&value) != 0)
        condition.Wait(&mutex, -1);
    mutex.Unlock();
}
