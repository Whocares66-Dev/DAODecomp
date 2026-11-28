struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};
struct RangeEntry
{
    int unk0, start;
    unsigned length;
    Ref *ref;
};
struct IndexRange
{
    RangeEntry *data;
    unsigned count;
};
struct CursorState
{
    int pad[3];
    Ref *ref;
    int pad10[3];
    IndexRange *owner;
    unsigned index;
    RangeEntry *FUN_00987770();
    void FUN_00987800();
};
struct Owner_009898A0
{
    unsigned short *text;
    CursorState *FUN_009898A0(CursorState *, int);
};
struct Unknown
{
    void FUN_0098AF20();
    void FUN_0098AFE0(int, unsigned, Ref **);
};
struct Buffer
{
    int pad[9];
    unsigned short unk24;
    void FUN_0098B5C0(unsigned, const unsigned short *, unsigned, unsigned, Ref *);
    void FUN_0098BD90(unsigned, Owner_009898A0 *, int, int, unsigned);
};
// Inserts text and copies the corresponding formatting ranges.
// FUNCTION: 0x0098BD90
void Buffer::FUN_0098BD90(unsigned a, Owner_009898A0 *source, int start, int dest, unsigned count)
{
    if (count > 0)
    {
        FUN_0098B5C0(a, source->text + start, dest, count, 0);
        CursorState cursor;
        source->FUN_009898A0(&cursor, start);
        unsigned left = count;
        while (cursor.index < cursor.owner->count && left > 0)
        {
            RangeEntry *entry = cursor.FUN_00987770();
            int offset;
            unsigned length = entry->length;
            if (entry->start < start)
            {
                offset = 0;
                length -= start;
                __assume(length <= 0xffffffffu);
                length += entry->start;
            }
            else
                offset = entry->start - start;
            if (length >= left)
                length = left;
            if (entry->ref)
                ((Unknown *)((char *)this + 0x10))->FUN_0098AFE0(offset + dest, length, &entry->ref);
            left -= length;
            cursor.FUN_00987800();
        }
        ((Unknown *)this)->FUN_0098AF20();
        ++unk24;
        if (cursor.ref)
            cursor.ref->unk8->release(cursor.ref, 0);
    }
}
