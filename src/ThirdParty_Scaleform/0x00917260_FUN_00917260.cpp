class GMutex { public: int opaque; void Lock(); void Unlock(); };
class GWaitCondition { public: int opaque; void NotifyAll(); };
class Waiter { public: char pad0[0x70]; int value70; int value74; char pad78[8]; GMutex mutex; char pad84[0x18]; GWaitCondition condition; void FUN_00917260(int first, int second); };
// Updates two values under a mutex and wakes all waiters.
// FUNCTION: 0x00917260
void Waiter::FUN_00917260(int first, int second) { mutex.Lock(); value74 = first; value70 = second; condition.NotifyAll(); mutex.Unlock(); }
