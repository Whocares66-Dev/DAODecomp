#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
class ScaleformWrapper { public: void FUN_0099ED30(int); };

class GMemory { public: static void __stdcall Free(void*); };
// Releases referenced resources and frees the object when its reference count reaches zero.
// FUNCTION: 0x00924950
void __fastcall FUN_00924950(int* p) {
    if (--p[0] == 0) {
        if (p[1]) ((ScaleformWrapper*)p[1])->FUN_0099ED30((int)p);
        if (p[6]) ((GFxResource*)p[6])->Release();
        if (p[5]) ((GFxResource*)p[5])->Release();
        int* q = (int*)p[3];
        if (InterlockedExchangeAdd((LONG*)(q + 2), -1) - 1 == 0) GMemory::Free(q);
        GMemory::Free(p);
    }
}
