class GWaitable {
public:
 virtual ~GWaitable();
 virtual bool IsSignaled() throw();
 virtual void* GetAcquireInterface();
 bool AddWaitHandler(void (*)(void*), void*) throw();
 bool RemoveWaitHandler(void (*)(void*), void*) throw();
 bool Wait(unsigned int) throw();
};
class GEvent {
public:
 int data[15];
 GEvent(bool, bool) throw();
 ~GEvent() throw();
 bool Wait(unsigned int) throw();
};
void FUN_00417BA0(void*);
unsigned __int64 FUN_0041A9D0() throw();
struct WaitContext { GWaitable* waitable; GEvent* event; };
// FUNCTION: 0x00417BC0
bool GWaitable::Wait(unsigned int timeout) throw()
{
 if (IsSignaled()) return true;
 if (!timeout) return false;
 GEvent event(false, false);
 WaitContext context = { this, &event };
 if (!AddWaitHandler(FUN_00417BA0, &context)) return false;
 if (IsSignaled()) {
  RemoveWaitHandler(FUN_00417BA0, &context);
  return true;
 }
 bool result = false;
 unsigned __int64 start = 0;
 unsigned remaining = timeout;
 if (timeout != 0xffffffff) start = FUN_0041A9D0();
 while (event.Wait(remaining)) {
  if (IsSignaled()) { result = true; break; }
  if (timeout != 0xffffffff) {
   unsigned elapsed = (unsigned)(FUN_0041A9D0() - start);
   if (elapsed >= timeout) break;
   remaining = timeout - elapsed;
  }
 }
 RemoveWaitHandler(FUN_00417BA0, &context);
 return result;
}



