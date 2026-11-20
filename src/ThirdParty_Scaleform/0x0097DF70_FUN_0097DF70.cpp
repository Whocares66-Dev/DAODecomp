struct Key { unsigned type, value; union { unsigned packed; struct { short part; unsigned char b, a; }; }; unsigned tail; };
struct Table { int unk0; unsigned mask; };
struct Lookup { Table* table; int FUN_0097C010(Key*, unsigned); };
typedef struct {
    char pad0[0x88];
    Lookup lookup;
    char* Find(Key* key);
    bool FUN_0097DF70(Key* key);
} Object;
// Looks up a key and reports whether its entry exists.
    __forceinline char* Object::Find(Key* key) {
        Key local;
        unsigned type = key->type;
        if (type == 0x40 || type == 0x80) {
            local.value = 0;
            local.part = 0;
            local.b = 0;
            local.a = 255;
            ((unsigned char*)&local.tail)[0] = 0;
            ((unsigned char*)&local.tail)[1] = 0;
        } else {
            local.packed = key->packed;
            local.value = key->value;
            local.tail = key->tail;
        }
        Table* table = lookup.table;
        local.type = type;

        if (table) {
            unsigned hash = local.value;
            if (type & 0x20000) hash ^= local.part;
            int index = lookup.FUN_0097C010(&local, table->mask & hash);
            if (index >= 0) {
                char* entry = (char*)table + index * 32 + 12;
                if (entry) return entry + 16;
            }
        }
        return 0;
    }



// FUNCTION: 0x0097DF70
bool Object::FUN_0097DF70(Key* key) { return Find(key) != 0; }

