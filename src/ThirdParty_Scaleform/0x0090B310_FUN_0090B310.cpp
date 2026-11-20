#include <windows.h>

struct GMemory { static void __stdcall Free(void* ptr); };

struct RefObj { int unk0; int unk4; volatile LONG refCount; };

struct RefPtr {
    RefObj* p;
    // Releases the reference-counted object; frees it when the count hits zero.
    void Release();
};

// FUNCTION: 0x0090B310
void RefPtr::Release()
{
    RefObj* obj = p;
    if (InterlockedExchangeAdd(&obj->refCount, -1) - 1 == 0)
        GMemory::Free(obj);
}
