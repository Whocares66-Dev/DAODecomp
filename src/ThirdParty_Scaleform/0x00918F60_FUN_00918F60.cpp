struct HashNode { unsigned flags; };
struct HashThing { HashNode* node; unsigned mask; };
struct InputThing { HashThing* thing; };
struct ResultThing { void* owner; int index; };
struct ThisThing {
    HashThing* hash;
    int FUN_00918960(InputThing*, unsigned);
    ResultThing* FUN_00918F60(ResultThing*, InputThing*);
};
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
// Hashes the input key and returns its matching index and owner, or an empty result.
// FUNCTION: 0x00918F60
ResultThing* ThisThing::FUN_00918F60(ResultThing* out, InputThing* input) {
    if (hash != 0) {
        HashNode* node = input->thing->node;
        unsigned flags = node->flags;
        const unsigned char* __restrict text = (const unsigned char*)node + 12;
        unsigned hashValue = FUN_0090F100(text, flags & 0x7fffffff, 0x1505);
        unsigned mask = hash->mask;
        int index = FUN_00918960(input, mask & hashValue);
        if (index >= 0) {
            out->owner = this;
            out->index = index;
            return out;
        }
    }
    out->owner = 0;
    out->index = 0;
    return out;
}

