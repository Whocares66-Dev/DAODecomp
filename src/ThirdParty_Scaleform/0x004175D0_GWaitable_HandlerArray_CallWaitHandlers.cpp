#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
class GLock { public: char data[4]; void Lock(); void Unlock(); };
class GWaitable { public: class HandlerArray { public:
 struct Handler { void (__cdecl *func)(void*); void* data; };
 class Array { public: Handler* data; unsigned size; unsigned capacity; void FUN_00417370(Array*); void FUN_004172D0(int); };
 volatile LONG RefCount; Array array; GLock lock; void CallWaitHandlers();
}; };
// FUNCTION: 0x004175D0
void GWaitable::HandlerArray::CallWaitHandlers() {
 GLock* locked=&lock; locked->Lock();
 if (array.size == 0) { locked->Unlock(); return; }
 if (array.size == 1) { array.data[0].func(array.data[0].data); locked->Unlock(); return; }
 { Array copy = {0,0,0}; copy.FUN_00417370(&array); unsigned count = copy.size; unsigned i=0; if (i<count) { Handler* data = copy.data; do { data[i].func(data[i].data); ++i; } while (i<count); locked=*(GLock* volatile*)&locked; } copy.FUN_004172D0(0); if (copy.data) GMemory::Free(copy.data); }
 locked->Unlock();
}



