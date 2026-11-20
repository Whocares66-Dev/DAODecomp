#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
class GLock { public: char data[4]; ~GLock(); };
class GWaitable {
public:
 class HandlerArray {
 public:
  class Array {
  public:
   void* data; int unk4; int unk8;
   void FUN_004172D0(int);
   ~Array() { FUN_004172D0(0); if (data) GMemory::Free(data); }
  };
  volatile LONG RefCount;
  Array array;
  GLock lock;
  __forceinline ~HandlerArray() {}
  void Release();
  void operator delete(void* p) { GMemory::Free(p); }
 };
};
// FUNCTION: 0x004176B0
void GWaitable::HandlerArray::Release() {
 if (InterlockedExchangeAdd(&RefCount, -1) - 1 == 0 && this) { lock.~GLock(); array.FUN_004172D0(0); if (array.data) GMemory::Free(array.data); GMemory::Free(this); }
}
