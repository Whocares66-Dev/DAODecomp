#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class GASFnCall { public: static void __cdecl GASFnCall_Constructor_or_Destructor(void*, void*, void*, int*, int, unsigned, int); };
// Forwards a call with the stack's current argument count.
// FUNCTION: 0x009351F0
void FUN_009351F0(void* a, void* b, void* c, int* p) {
 unsigned count = ((p[2] - p[3]) >> 4) + (p[7] << 5) - 32;
 _ReadWriteBarrier();
 GASFnCall::GASFnCall_Constructor_or_Destructor(a,b,c,p,0,count+1,0);
}
