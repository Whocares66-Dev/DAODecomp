class GMutex { public: char pad[0x1c]; void Lock(); void Unlock(); };
class GWaitCondition { public: char pad[0x10]; void NotifyAll(); };
class FUN_009173F0_owner {
public:
    char pad0[0x6c];
    int value;
    GMutex mutex;
    GWaitCondition condition;
    void FUN_009173F0(int value);
};
// FUNCTION: 0x009173F0
void FUN_009173F0_owner::FUN_009173F0(int value) {
    mutex.Lock();
    this->value = value;
    condition.NotifyAll();
    mutex.Unlock();
}
