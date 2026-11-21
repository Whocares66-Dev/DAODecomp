#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Data { int unk0[10]; };
void __fastcall FUN_009CEB60(Data*);
void* __fastcall FUN_009CED80(void*);
namespace GMemory { void __stdcall Free(void*); }
class GFxArrayData { public:
 Data* data; unsigned size; unsigned capacity;
 void FUN_00979560(unsigned); void FUN_009478A0(unsigned);
 __forceinline void ClearAllocation() {
  unsigned flags=capacity>>30;
  if(flags) {
   if((unsigned char)(flags>>1)&1) { if((capacity&0x3fffffff)>0) return; }
   if((unsigned char&)flags&1) return;
  }
  capacity &= 0xc0000000;
  _ReadWriteBarrier();
  if(data) GMemory::Free(data);
  data=0;
 }
};
// Resizes the array, destroying or constructing elements as needed.
// FUNCTION: 0x009478A0
void GFxArrayData::FUN_009478A0(unsigned n) {
 unsigned old=size; size=n;
 if(n<old) { for(unsigned i=n;i<old;++i) FUN_009CEB60(data+i); }
 unsigned raw=capacity;
 unsigned c=raw&0x3fffffff;
 if(((unsigned __int64)n<<32)==0) ClearAllocation();
 else if(size>c || size<=(c>>1)) FUN_00979560(size+(size>>2));
 if(old<n) { for(unsigned i=old;i<n;++i) { Data* p=data+i; if(p) FUN_009CED80(p); } }
}
