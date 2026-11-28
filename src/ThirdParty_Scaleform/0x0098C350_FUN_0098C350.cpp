#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Entry;
struct Array
{
    Entry **unk0;
    int unk4;
    void FUN_0098C1B0(int);
};
struct Buffer
{
    void *unk0;
    void FUN_00986B80(int);
};
struct Handler
{
    int unk0;
    int unk4;
    void (**unk8)();
};
struct Entry
{
    int unk0[3];
    Handler *unkC;
    Buffer unk10;
};

// Removes an indexed entry and shifts the remaining entries down.
// FUNCTION: 0x0098C350
void __fastcall FUN_0098C350(Array *self, void *, int index)
{
    if (self->unk4 == 1)
    {
        self->FUN_0098C1B0(0);
        return;
    }
    Entry *entry = self->unk0[index];
    if (entry)
    {
        entry->unk10.FUN_00986B80(0);
        if (entry->unk10.unk0)
            GMemory::Free(entry->unk10.unk0);
        Handler *handler = entry->unkC;
        if (handler)
            ((void(__fastcall *)(Handler *, int))handler->unk8[1])(handler, 0);
        GMemory::Free(entry);
    }
    memmove(&self->unk0[index], &self->unk0[index + 1], (self->unk4 - index - 1) * 4);
    --self->unk4;
}
