struct Header
{
    int unk0;
    unsigned int limit;
};

struct Cursor
{
    Header *unk0;
    int unk4;
    unsigned int index;
    int pad0c[3];
    int unk18;
    int unk1c;

    int FUN_009DC020() const;
};

// Returns false when the index is below the limit and the flag is set.\n//
// FUNCTION: 0x009DC020
int Cursor::FUN_009DC020() const
{
    if (index < unk0->limit && unk1c != 0)
    {
        return 0;
    }
    return 1;
}
