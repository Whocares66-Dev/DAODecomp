#include <string.h>

struct TypeInfo { void* unk0; unsigned unk4; };
typedef struct ArrayData {
    unsigned unk0;
    unsigned unk4;
    char* unk8;
    TypeInfo* unkC;
    void FUN_009E3450(unsigned, bool);
    void FUN_009E34F0(const ArrayData*);
} ArrayData;

// Appends the elements of another array when their types match.
// FUNCTION: 0x009E34F0
void ArrayData::FUN_009E34F0(const ArrayData* other)
{
    if (unkC->unk0 == other->unkC->unk0 && unkC->unk0 != 0) {
        FUN_009E3450(other->unk0 + unk0, false);
        unsigned added = (volatile const unsigned&)other->unk0;
        unsigned oldCount = (volatile unsigned&)unk0;
        unsigned count = added + oldCount;
        if (unk4 >= count) {
            unk0 = count;
            if (other->unk8)
                memcpy(unk8 + (count - other->unk0) * unkC->unk4, other->unk8, unkC->unk4 * other->unk0);
        }
    }
}



