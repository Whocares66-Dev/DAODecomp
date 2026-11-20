#include <windows.h>
#include <string.h>
class GMemory { public: static void __stdcall Free(void*); };
struct GStringData { int unk0; int unk4; LONG refs; char text[1]; };
// Compares two values and releases their string data.
// FUNCTION: 0x009A9B10
bool FUN_009A9B10(int a, GStringData* b, int c, int d, GStringData* e)
{
    bool result = a == d && strcmp(b->text, e->text) == 0;
    if (InterlockedExchangeAdd(&b->refs, -1) - 1 == 0) GMemory::Free(b);
    if (InterlockedExchangeAdd(&e->refs, -1) - 1 == 0) GMemory::Free(e);
    return result;
}

