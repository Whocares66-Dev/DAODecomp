struct EntryValue { bool FUN_0090B110(int*); };
struct Entry { int next; int hash; EntryValue value; int pad; };
struct Table { int pad[2]; Entry entries[1]; };
// Searches the chain for a matching value and returns its index.
// FUNCTION: 0x0090B250
int __fastcall FUN_0090B250(Table** table, void*, int* key, int index)
{
    Entry* entry = &(*table)->entries[index];
    int current = index;
    if (entry->next != -2 && entry->hash == index) {
        do {
            if (entry->hash == index && entry->value.FUN_0090B110(key))
                return current;
            current = entry->next;
            if (current == -1) break;
            entry = &(*table)->entries[current];
        } while (true);
    }
    return -1;
}
