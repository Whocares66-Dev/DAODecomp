struct Entry { int value; int pad[15]; int key; };
struct Array { int pad[12]; Entry** first; Entry** volatile last; };
struct Lookup { Array* array; };
// Searches the wrapped array for an entry with the given key.
// FUNCTION: 0x008BC700
int __fastcall FUN_008BC700(Lookup* self, void*, int key) {
    Array* a = self->array;
    int result = 0;
    if (a && key) {
        unsigned i = 0;
        if (i < (unsigned)(a->last - a->first)) {
        Entry** p = (Entry** volatile&)a->first;
        do {
            Entry* entry = *p;
            if (entry->key == key) { result = entry->value; break; }
            ++i; ++p;
        } while (i < (unsigned)(a->last - a->first));
        }
    }
    return result;
}



