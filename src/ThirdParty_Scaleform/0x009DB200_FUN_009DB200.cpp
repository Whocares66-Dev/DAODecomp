#include <string.h>
struct Ref; struct RefOps { void (__fastcall *AddRef)(Ref*); void (__fastcall *Release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct Entry { int unk0; Ref* unk4; };
class FUN_009DB200_owner {
public:
    Entry* unk0; unsigned unk4;
    void FUN_0096A4B0(unsigned);
    void FUN_009DB200(unsigned, const Entry*);
};
// Inserts an entry and retains its referenced object.
// FUNCTION: 0x009DB200
void FUN_009DB200_owner::FUN_009DB200(unsigned index, const Entry* entry) {
    FUN_0096A4B0(unk4 + 1);
    if (index < unk4 - 1) {
        memmove(unk0 + index + 1, unk0 + index, (unk4 - index - 1) * sizeof(Entry));
    }
    Entry* dest = unk0 + index;
    if (dest) {
        dest->unk4 = 0;
        dest->unk0 = entry->unk0;
        Ref* ref = entry->unk4;
        if (ref) ref->unk8->AddRef(ref);
        if (dest->unk4) dest->unk4->unk8->Release(dest->unk4, 0);
        dest->unk4 = entry->unk4;
    }
}


