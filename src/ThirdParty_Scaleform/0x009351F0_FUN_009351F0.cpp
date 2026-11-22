#include <intrin.h>
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
bool __cdecl FUN_00934040(GASValue*, GASValue*, void*, int*, int, unsigned, int);
// Forwards a call with the stack's current argument count.
// FUNCTION: 0x009351F0
void FUN_009351F0(void* a, void* b, void* c, int* p) {
 unsigned count = ((p[2] - p[3]) >> 4) + (p[7] << 5) - 32;
 _ReadWriteBarrier();
 FUN_00934040((GASValue*)a,(GASValue*)b,c,p,0,count+1,0);
}
