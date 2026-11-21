#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
class GMatrix2D { public: float m[6]; void SetIdentity(); };
struct Entry { float a,b,c,d; GMatrix2D matrix; };
class GFxArrayData { public: Entry* data; unsigned size, capacity; void FUN_00979560(unsigned); void FUN_009D5070(unsigned);
 __forceinline void ReserveZero(unsigned n) {
 unsigned flags = capacity >> 30;
 if (flags) {
  if ((unsigned char)(flags >> 1) & 1) { if (n < (capacity & 0x3fffffff)) return; }
  if ((flags & 1) && !n) return;
 }
 capacity = (capacity & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; }
 }
};
// Resizes the array and initializes newly added entries.
// FUNCTION: 0x009D5070
void GFxArrayData::FUN_009D5070(unsigned n) {
 unsigned old = size; unsigned count = capacity & 0x3fffffff; size = n;
 if (!n) ReserveZero(n);
 else if (n > count || n <= (count >> 1)) FUN_00979560(n + (n >> 2));
 for (unsigned i = old; i < n; ++i) {
   Entry* p = data + i;
   if (p) { p->a = 1.0000000150474662e30f; p->b = 1.0000000150474662e30f; p->c = -1.0000000150474662e30f; p->d = -1.0000000150474662e30f; p->matrix.SetIdentity(); }
 }
}
