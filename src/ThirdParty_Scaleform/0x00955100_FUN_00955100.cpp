#include <string.h>
struct Ref { int pad[2]; struct Ops* ops; };
struct Ops { void* unused; void (__fastcall *release)(Ref*, int); };
struct Entry { int unk0; Ref* unk4; };
struct Array { Entry* entries; unsigned count; void FUN_00951750(int); void FUN_00955100(unsigned); };

__forceinline void ReleaseRef(Ref** p) { if (*p) (*p)->ops->release(*p, 0); }
// Removes an entry and releases its associated reference.
// FUNCTION: 0x00955100
void Array::FUN_00955100(unsigned index) {
    if (count == 1) { FUN_00951750(0); return; }
    ReleaseRef(&entries[index].unk4);
    memmove(entries + index, entries + index + 1, (count - index - 1) * sizeof(Entry));
    --count;
}


