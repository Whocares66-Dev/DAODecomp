#include <string.h>
struct GFxEntry;
struct GFxEntryOps { void* unk0; void (__fastcall *release)(GFxEntry*, int); };
struct GFxEntry { int unk0; int unk4; GFxEntryOps* unk8; };
struct Data { GFxEntry** entries; unsigned count; void FUN_00951840(unsigned); void FUN_0096B5A0(unsigned index); };
// Removes an entry and shifts subsequent entries down.
// FUNCTION: 0x0096B5A0
void Data::FUN_0096B5A0(unsigned index) {
    Data* self = this;
    if (self->count == 1) { self->FUN_00951840(0); return; }
    GFxEntry*& entry = self->entries[index];
    if (entry) entry->unk8->release(entry, 0);
    memmove(self->entries + index, self->entries + index + 1, (self->count - index - 1) * 4);
    --self->count;
}
