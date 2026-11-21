#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
Math::VectorUA4f::VectorUA4f() { x=0.0f; y=0.0f; z=0.0f; w=0.0f; }
namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData {
 Math::VectorUA4f* data; unsigned size; unsigned capacity;
 void FUN_009229C0(unsigned);
 void FUN_0095CEE0(unsigned);
 __forceinline void ClearCapacity() {
 unsigned mode=capacity >> 30;
 if (mode) {
  if ((unsigned char)(mode >> 1) & 1) { if ((capacity & 0x3fffffff)>0) return; }
  if (mode & 1) return;
 }
 capacity &= 0xc0000000;
 if(data) GMemory::Free(data);
 data=0;
 }
};
// Resizes the array and constructs newly added vectors.
// FUNCTION: 0x0095CEE0
void GFxArrayData::FUN_0095CEE0(unsigned n) {
 unsigned old = size; unsigned count = capacity & 0x3fffffff;
 size=n;
 if(!n) ClearCapacity();
 else if(n>count || n<=count/2) FUN_009229C0(n+n/4);
 for(unsigned i=old;i<n;++i) { Math::VectorUA4f* p=data+i; if(p) p->VectorUA4f::VectorUA4f(); }
}
