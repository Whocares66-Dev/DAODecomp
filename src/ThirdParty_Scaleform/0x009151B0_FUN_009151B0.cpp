namespace GMemory { void __stdcall Free(void*); }
struct EntryObject;
struct EntryMethods { void* unk0; void (__fastcall *release)(EntryObject*, int); };
struct EntryObject { int unk0, unk4; EntryMethods* unk8; };
struct Entry { int unk0, unk4; EntryObject* unk8; };
struct Table { int unk0, unk4; Entry entries[1]; };
// Releases occupied entries and frees the table.
// FUNCTION: 0x009151B0
void __fastcall FUN_009151B0(Table** table) {
    if (*table) {
        unsigned count = (*table)->unk4;

        for (unsigned index = 0; index <= count; ++index) {
            Entry* entry = &(*table)->entries[index];
            if (entry->unk0 != -2) {
                if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
                entry->unk0 = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}




