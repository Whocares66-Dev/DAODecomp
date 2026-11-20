#include <windows.h>
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void __stdcall Free(void*); }
struct FUN_0090EF60 { unsigned value; unsigned unk4; volatile LONG unk8; char data[1]; __forceinline bool IsUnique() const { return unk8 == 1; } };
unsigned FUN_0090EE90();

__forceinline void CopyText(char* dest, const char* src, unsigned n) { memcpy(dest, src, n); dest[n] = 0; }
__forceinline LONG Decrement(volatile LONG* count) { return InterlockedExchangeAdd(count, -1) - 1; }
struct RCPtr {
    FUN_0090EF60* p;
    FUN_0090EF60* FUN_0090EFD0(unsigned, unsigned, unsigned, bool);
    void FUN_0090EF80(unsigned, bool);
    void FUN_0090F970(const char*);
};
// Appends a null-terminated string to the reference-counted buffer.
// FUNCTION: 0x0090F970
void RCPtr::FUN_0090F970(const char* text)
{
    if (!text) text = "";
    unsigned n = strlen(text);
    _ReadWriteBarrier();
    unsigned old = p->value & 0x7fffffff;
    unsigned total = old + n;
    if (p->IsUnique()) {
        FUN_0090EF80(total, false);
        char* dest = p->data + old;
        CopyText(dest, text, n);
        return;
    }
    FUN_0090EF60* result = FUN_0090EFD0(FUN_0090EE90(), 1, total, false);
    CopyText(result->data, p->data, old);
    char* dest = result->data + old;
    CopyText(dest, text, n);
    FUN_0090EF60* prev = p;
    if (Decrement(&prev->unk8) == 0) GMemory::Free(prev);
    p = result;
}

