struct FUN_00990BB0_This { char pad[0x1c]; void* state; void FUN_00990BB0(int); };
struct Entry { int pad; int key; int pad2[9]; };
struct FUN_009DBEF0_t { Entry* entries; unsigned count; Entry* Find(int); };
struct FUN_009988D0_This { char pad0[0x10]; FUN_00990BB0_This* buffer; char pad1[0x50]; unsigned short flags; void FUN_009988D0(); };
// Clears the active entry from the buffer state when one is found.
// FUNCTION: 0x009988D0
void FUN_009988D0_This::FUN_009988D0() {
    flags &= 0xfeff;
    FUN_009DBEF0_t* table = (FUN_009DBEF0_t*)buffer->state;
    if (table) {
        Entry* entry = table->Find(0x7ffffffe);
        if (entry && entry->key) {
            entry->key = 0;
            buffer->FUN_00990BB0((int)entry);
        }
    }
}
