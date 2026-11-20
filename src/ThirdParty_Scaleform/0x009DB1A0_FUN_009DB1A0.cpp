#include <string.h>
struct EntryObject {
    int unk0, unk4;
    struct VTable { void* unk0; void (__fastcall *release)(EntryObject*, int); } *unk8;
};
struct Entry { int unk0; EntryObject* unk4; };
typedef struct {
    Entry* unk0;
    int unk4;
    void FUN_0096A4B0(int);
    void FUN_009DB1A0(int);
} Array;
// Removes an entry and releases its associated object.
// FUNCTION: 0x009DB1A0
void Array::FUN_009DB1A0(int index) {
    if (unk4 == 1) { FUN_0096A4B0(0); return; }
    EntryObject*& obj = unk0[index].unk4;
    if (obj) obj->unk8->release(obj, 0);
    memmove(&unk0[index], &unk0[index + 1], (unk4 - index - 1) * sizeof(Entry));
    --unk4;
}

