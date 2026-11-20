#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct TypeInfo { void* unk0; unsigned unk4; };
struct ArrayData {
    unsigned unk0, unk4;
    char* unk8;
    TypeInfo* unkC;
    void FUN_009E3450(unsigned, bool);
};
// Resizes the array allocation while preserving its existing elements.
// FUNCTION: 0x009E3450
void ArrayData::FUN_009E3450(unsigned count, bool shrink)
{
    if (count != unk4 && unkC->unk0) {
        if (count < unk0) count = unk0;
        if ((count > unk4 || (shrink && unk4 != count)) && count) {
            char* data = (char*)GMemory::Alloc(unkC->unk4 * count);
            if (data) {
                if (unk8) {
                    memcpy(data, unk8, unkC->unk4 * unk0);
                    GMemory::Free(unk8);
                }
                unk4 = count;
                unk8 = data;
            }
        }
    }
}
