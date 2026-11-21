class GFx_PagedPairArray {
public:
    struct Page {
        unsigned unk0;
        unsigned mask;
    };

    struct Key {
        unsigned unk0;
        unsigned short unk4;
        unsigned char unk6, unk7, unk8, unk9, unkA;
        signed char unkB;
    };

    Page* page;
    int FUN_009DECC0(const Key* key);
    int FUN_009DD520(const Key* key, unsigned bucket);
};

// Looks up a key in its hash bucket and returns -1 if the table is unallocated.
// FUNCTION: 0x009DECC0
int GFx_PagedPairArray::FUN_009DECC0(const Key* key)
{
    Page* p = page;
    if (!p)
        return -1;

    return FUN_009DD520(key,
        ((key->unkB & 0xffu) ^ (key->unk9 * 2u) ^ key->unkA ^ key->unk8 ^
         key->unk7 ^ key->unk6 ^ key->unk4 ^ (key->unk0 >> 6) ^ key->unk0) & p->mask);
}
