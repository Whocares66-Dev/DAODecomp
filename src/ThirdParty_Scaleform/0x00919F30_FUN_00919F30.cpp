struct RefHandle { RefHandle* Assign(const RefHandle&); };
struct HashNode { unsigned flags; };
struct HashThing { HashNode* node; unsigned mask; };
struct InputThing { HashNode* thing; };
struct ThisThing {
    HashThing* hash;
    int FUN_00918960(InputThing**, unsigned);
    bool FUN_00919F30(InputThing*, RefHandle*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Finds a key and copies its associated handle when requested.
// FUNCTION: 0x00919F30
bool ThisThing::FUN_00919F30(InputThing* input, RefHandle* out) {
    InputThing* key = input;
    (InputThing* volatile&)input = key;
    if (hash) {
        HashNode* node = key->thing;
        unsigned flags = node->flags;
        const unsigned char* __restrict text = (const unsigned char*)node + 12;
        unsigned value = FUN_0090F100(text, flags & 0x7fffffff, 0x1505);
        unsigned mask = hash->mask;
        int index = FUN_00918960(&input, mask & value);
        if (index >= 0) {
            RefHandle* entry = (RefHandle*)((char*)hash + 12 + index * 16);
            if (entry) {
                if (out) out->Assign(*(RefHandle*)((char*)entry + 4));
                return true;
            }
        }
    }
    return false;
}






