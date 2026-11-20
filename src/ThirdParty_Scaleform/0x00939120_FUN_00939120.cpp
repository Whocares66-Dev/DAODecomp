struct NodeValue { char pad[16]; unsigned hash; };
struct FUN_00980C80_owner { void FUN_00980E50(const FUN_00980C80_owner&); };
struct Entry { int key; FUN_00980C80_owner value; char pad[12]; };
struct HashData { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct HashTable {
    HashData* data;
    int FUN_009350E0(NodeValue** key, unsigned index);
    FUN_00980C80_owner* FUN_009386A0(NodeValue** key);
};
struct FUN_00939120_owner {
    char pad[0x274]; HashTable table;
    bool FUN_00939120(const unsigned char* type, NodeValue** key, FUN_00980C80_owner* out);
};
// Looks up a key in the appropriate table and optionally copies its value.
// FUNCTION: 0x00939120
bool FUN_00939120_owner::FUN_00939120(const unsigned char* type, NodeValue** key, FUN_00980C80_owner* out) {
    FUN_00980C80_owner* value;
    if (type[4] > 6) {
        HashData* data = table.data;
        value = 0;
        if (data) {
            int i = table.FUN_009350E0(key, (*key)->hash & data->mask);
            if (i >= 0) {
                Entry* entry = &data->entries[i];
                if (entry) value = &entry->value;
            }
        }
    } else {
        value = table.FUN_009386A0(key);
    }
    if (!value) return false;
    if (out) out->FUN_00980E50(*value);
    return true;
}
