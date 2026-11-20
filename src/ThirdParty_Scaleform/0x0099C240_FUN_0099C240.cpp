struct HNode { int pad[4]; unsigned hash; };
struct Output { void FUN_00983480(const unsigned char* data); };
struct HashSet {
    void* table;
    unsigned FindIndex(HNode* const* key, unsigned index);
    bool FUN_0099C240(HNode* const* key, Output* out);
};
struct EntryRecord { int pad0; unsigned char data[20]; };
// Looks up a hashed entry and optionally copies its value to the output.
// FUNCTION: 0x0099C240
bool HashSet::FUN_0099C240(HNode* const* key, Output* out)
{
    void* entries = table;
    if (entries != 0) {
        
        int found = FindIndex(key, (*key)->hash & *(unsigned*)((char*)entries + 4));
        if (found >= 0) {
            EntryRecord* record = (EntryRecord*)((char*)entries + 12 + found * 24);
            if (record == 0) return false;
            if (out != 0) {
                const unsigned char* data = record->data;
                out->FUN_00983480(data);
                ((unsigned char*)out)[1] = data[1];
            }
            return true;
        }
    }
    return false;
}




