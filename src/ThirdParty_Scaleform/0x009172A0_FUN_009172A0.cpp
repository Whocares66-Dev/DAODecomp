class GMutex { public: void Lock(); void Unlock(); };
class GWaitCondition { public: void NotifyAll(); };
struct FUN_009172A0_context { int pad[32]; GMutex mutex; int pad2[6]; GWaitCondition condition; };
// FUNCTION: 0x009172A0
void __fastcall FUN_009172A0(FUN_009172A0_context* self) {
    self->mutex.Lock();
    self->condition.NotifyAll();
    self->mutex.Unlock();
}
