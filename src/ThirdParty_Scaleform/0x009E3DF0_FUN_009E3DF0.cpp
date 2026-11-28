struct Entry
{
    char pad0[0x10];
    int unk10;
    unsigned unk14, unk18;
    char pad1[4];
    int unk20;
    char pad2[4];
    int unk28;
    unsigned unk2C;
};
struct List
{
    unsigned count;
    int unk4;
    Entry **entries;
};
class ScaleformBuffer
{
  public:
    int unk0;
    char pad4[0xe8];
    int *unkEC;
    unsigned unkF0, unkF4;
    unsigned FUN_009E3DB0();
    void FUN_009E3DF0(List *);
};
// Clears the counters and updates each entry's accumulated state.
// FUNCTION: 0x009E3DF0
void ScaleformBuffer::FUN_009E3DF0(List *list)
{
    *unkEC = 0;
    for (unsigned i = unkF0; i <= unkF4; ++i)
        unkEC[i] = 0;
    unsigned prev = 0;
    for (unsigned i = 0; i < list->count; ++i)
    {
        Entry *e = list->entries[i];
        e->unk2C &= ~4;
        if (!(e->unk2C & 2))
        {
            unsigned k = e->unk14;
            unsigned j = e->unk18;
            if (!unk0)
            {
                unkEC[k] += e->unk10;
                unkEC[j] -= e->unk10;
            }
            else
            {
                unkEC[k] ^= 1;
                unkEC[j] ^= 1;
            }
            unsigned value = FUN_009E3DB0();
            e->unk28 = value;
            e->unk20 = prev;
            if (prev != value)
                e->unk2C |= 4;
            prev = value;
        }
    }
}
