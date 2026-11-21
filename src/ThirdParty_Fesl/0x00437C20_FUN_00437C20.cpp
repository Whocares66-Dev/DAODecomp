struct Entry { char pad[0x70]; int unk70; int unk74; char tail[0x10]; };
struct Group { char pad[0x50]; Entry* unk50; Entry* unk54; char tail[0xc]; };
struct FeslData { char pad[0x48]; int unk48; char pad4c[0x94]; Group* unkE0; Group* unkE4; };
// Clears entry fields in each group unless the state is 3.
// FUNCTION: 0x00437C20
void __fastcall FUN_00437C20(FeslData* self, void*, int unused) {
    if (self->unk48 != 3) {
        Group* group = self->unkE0;
        Group* end = self->unkE4;
        Group* cursor = group;
        for (; group != end; ++group, ++cursor) {
            Entry* entry = cursor->unk50;
            Entry* endEntry = cursor->unk54;
            Entry* cursorEntry = entry;
            for (; entry != endEntry; ++entry, ++cursorEntry) {
                cursorEntry->unk70 = -1;
                cursorEntry->unk74 = 0;
            }
        }
    }
}
