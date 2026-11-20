namespace OC3Ent { namespace Face {
struct FxName {
    struct Entry { int value; } *entry;
    static Entry* NullName;
    __forceinline bool Equal(const FxName* other) { if (entry) return entry->value == other->entry->value; entry = NullName; return entry->value == other->entry->value; }
};
}}
struct Record { int unk0; OC3Ent::Face::FxName name; };
struct Table { Record** entries; int unk4; unsigned count; };
extern Table* DAT_00C4BD70;

// Finds the record whose name matches the supplied name.
// FUNCTION: 0x00A101C0
Record* FUN_00A101C0(const OC3Ent::Face::FxName* name)
{
    if (DAT_00C4BD70) {
        unsigned count = DAT_00C4BD70->count;
        for (unsigned i = 0; i < count; ++i) {
            OC3Ent::Face::FxName* current = &DAT_00C4BD70->entries[i]->name;
            if (current->Equal(name))
                return DAT_00C4BD70->entries[i];
        }
    }
    return 0;
}
