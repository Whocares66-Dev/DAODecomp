#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Entry { unsigned next, flags, value; short extra, pad; int pad2[4]; };
struct Header { int unk0; unsigned mask; Entry entries[1]; };
struct Key { unsigned flags, unk4, extra; };
struct Table { Header* header; unsigned Find(Key** key, unsigned index); };
// Looks up a key in a bucket chain, comparing its tagged value and optional short payload.
// FUNCTION: 0x0097D960
unsigned Table::Find(Key** key, unsigned index) {
    unsigned result = index;
    Header* data = header;
    Entry* entry = data->entries + index;
    if (entry->next != 0xfffffffe) {
        unsigned mask = data->mask;
        unsigned value = entry->value;
        if ((entry->flags & 0x20000) != 0) value ^= (int)entry->extra;
        if ((value & mask) == index) {
            for (;;) {
                value = entry->value;
                if ((entry->flags & 0x20000) != 0) value ^= (int)entry->extra;
                _ReadWriteBarrier();
                if ((value & mask) == index && entry->flags == (*key)->flags &&
                    ((entry->flags & 0x20000) == 0 || entry->extra == (short)(*key)->extra))
                    return result;
                result = entry->next;
                if (result == 0xffffffff) break;
                entry = data->entries + result;
            }
        }
    }
    return -1;
}



