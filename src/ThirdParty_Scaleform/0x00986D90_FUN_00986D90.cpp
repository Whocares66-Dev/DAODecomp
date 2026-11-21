struct Value { char FUN_00985BA0(int value); };
struct Entry { int next; int hash; Value* value; };
struct Table { int pad[2]; Entry entries[1]; };

// Searches a chain of entries for a matching value.
// FUNCTION: 0x00986D90
int __fastcall FUN_00986D90(Table** self, void*, int* key, int hash) {
    Entry* entry = &(*self)->entries[hash];
    int index = hash;
    if (entry->next != -2 && entry->hash == hash) {
        do {
            if (entry->hash == hash) {
                Value* value = entry->value;
                int lookup = *key;
                char equal = value->FUN_00985BA0(lookup);
                if (equal) return index;
            }
            index = entry->next;
            if (index == -1) break;
            entry = &(*self)->entries[index];
        } while (true);
    }
    return -1;
}

