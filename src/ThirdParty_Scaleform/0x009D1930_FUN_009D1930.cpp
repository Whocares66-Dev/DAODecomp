#include <intrin.h>
class GMemory { public: static void __stdcall Free(void*); };
class GMatrix2D { public: float m[6]; void SetIdentity(); };
class GFxArrayData {
public:
 GMatrix2D* data; unsigned size; unsigned capacity;
 __forceinline void ReserveZero() {
 unsigned flags = capacity >> 30;
 if (flags) {
  if ((unsigned char)(flags >> 1) & 1) { if (0 < (capacity & 0x3fffffff)) return; }
  if ((flags & 1)) return;
 }
 capacity = capacity & 0xc0000000;
 _ReadWriteBarrier();
 if (data) GMemory::Free(data);
 data = 0;
 }
 void FUN_00946FD0(unsigned);
 void FUN_009D1930(unsigned);
};
// Resizes the array and initializes newly added matrices.
// FUNCTION: 0x009D1930
void GFxArrayData::FUN_009D1930(unsigned n) {
 unsigned count = capacity & 0x3fffffff;
 unsigned old = size;
 size = n;
 if (!n) ReserveZero();
 else if (n > count || n <= (count >> 1)) FUN_00946FD0(n + (n >> 2));
 for (unsigned i = old; i < n; ++i) {
  GMatrix2D* p = data + i;
  if (p) p->SetIdentity();
 }
}
