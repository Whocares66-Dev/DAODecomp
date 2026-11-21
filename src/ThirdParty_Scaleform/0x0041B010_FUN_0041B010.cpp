#include <string.h>
class GLock { public: void Lock(); void Unlock(); };
#pragma pack(push, 4)
class GStandardAllocator {
public:
 virtual void vfunction1();
 virtual void* vfunction2(unsigned);
 virtual void vfunction3(void*);
 char pad4[0x10];
 struct Bucket { unsigned size; char pad[16]; } buckets[47];
 char pad3c0[0x518-0x14-47*20];
 unsigned count;
 char pad51c[4];
 unsigned __int64 increased;
 unsigned __int64 decreased;
 char pad530[0x20];
 GLock lock;
 void* FUN_0041B010(void*, unsigned);
};
#pragma pack(pop)
// Resizes an allocation, reusing its block when its capacity permits.
// FUNCTION: 0x0041B010
void* GStandardAllocator::FUN_0041B010(void* p, unsigned size) {
 unsigned oldSize = 0;
 if (p) oldSize = ((unsigned*)p)[-1];
 if (!size) { vfunction3(p); return 0; }
 unsigned capacity = 0;
 if (p) {
  int index = ((unsigned char*)p)[-6] & 0x7f;
  if (index > 46) capacity = ((unsigned*)p)[-3];
  else capacity = buckets[index].size - 2;
  capacity -= 4;
 }
 unsigned copySize;
 if (size <= capacity && size > (capacity >> 1)) {
  lock.Lock();
  ++count;
  if (size > oldSize) increased += size - oldSize;
  else decreased += oldSize - size;
  ((unsigned*)p)[-1] += size - oldSize;
  lock.Unlock();
  return p;
 }
 if (size <= capacity) copySize = size; else copySize = capacity;
 lock.Lock(); ++count; lock.Unlock();
 void* result = vfunction2(size);
 if (!result) return capacity >= size ? p : 0;
 memcpy(result, p, copySize);
 if (capacity) vfunction3(p);
 return result;
}


