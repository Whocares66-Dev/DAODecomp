class GMutex { public: int pad[7]; void Lock(); void Unlock(); };
class GWaitCondition { public: bool Wait(GMutex*, unsigned); };
unsigned __int64 FUN_0041A9D0();
class GSemaphore { public: int pad0[6]; int count; volatile int unk1C; GMutex mutex; GWaitCondition condition; bool ObtainSemaphore(int, unsigned); };
// FUNCTION: 0x00417040
bool GSemaphore::ObtainSemaphore(int n, unsigned timeout) {
 if (n > count) return false;
 mutex.Lock();
 if (unk1C + n <= count) { unk1C += n; mutex.Unlock(); return true; }
 if (timeout) {
  if (timeout == -1U) {
   if (unk1C + n > count) do { condition.Wait(&mutex, -1U); } while (unk1C + n > count);
  } else {
   unsigned __int64 start = FUN_0041A9D0();
   bool waited = condition.Wait(&mutex, timeout);
   while (waited) {
    if (unk1C + n <= count) goto success;
    unsigned elapsed = (unsigned)(FUN_0041A9D0() - start);
    if (elapsed >= timeout) break;
    waited = condition.Wait(&mutex, timeout - elapsed);
   }
   mutex.Unlock(); return false;
  }
 success:
  unk1C += n; mutex.Unlock(); return true;
 }
 mutex.Unlock(); return false;
}
