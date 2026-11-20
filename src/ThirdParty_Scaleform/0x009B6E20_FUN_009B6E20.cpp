struct FUN_009B6E20 { int pad0[13]; void* unk34; unsigned unk38; unsigned unk3C; void Free(); };
namespace GMemory { void __stdcall Free(void* ptr); }
// FUNCTION: 0x009B6E20
void FUN_009B6E20::Free() {
    unsigned flags = unk3C;
    unsigned top = flags >> 30;
    unk38 = 0;
    unsigned char hi = (unsigned char)(top >> 1);
    if (top == 0) goto cleanup;
    if ((hi & 1) == 0) goto bit30;
    if ((flags & 0x3fffffff) > 0) return;
bit30:
    if (top & 1) return;
cleanup:
    unk3C = flags & 0xc0000000;
    if (unk34) GMemory::Free(unk34);
    unk34 = 0;
}
