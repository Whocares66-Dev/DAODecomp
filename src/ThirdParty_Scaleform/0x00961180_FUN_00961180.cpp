namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct PageTable
{
    unsigned size;
    int unk4, unk8;
    unsigned char **pages;
};
struct Reader
{
    PageTable *object;
    unsigned GetByte(unsigned) const;
    unsigned FUN_0095DEE0(unsigned, unsigned *);
    __forceinline unsigned char byte(unsigned n) const
    {
        return object->pages[n >> 12][n & 4095];
    }
    __forceinline unsigned short word(unsigned n) const
    {
        return (unsigned short)(byte(n) | (byte(n + 1) << 8));
    }
};
struct Data
{
    int pad0[4];
    Reader reader;
    unsigned unk14, unk18, unk1c, unk20, unk24, unk28;
    unsigned char *unk2c;
    unsigned unk30, unk34;
    float unk38, unk3c, unk40;
    unsigned FUN_00961180(unsigned pos);
};
// Reads a string and its associated records from paged data.
// FUNCTION: 0x00961180
unsigned Data::FUN_00961180(unsigned pos)
{
    Reader *r = &reader;
    if (r->object->size < pos + 15)
        return 0;
    unsigned len = 0;
    if (((unsigned char **volatile &)r->object->pages)[pos >> 12][pos & 4095])
    {
        PageTable *table = r->object;
        unsigned char **pages = table->pages;
        unsigned n = pos;
        do
        {
            ++len;
            ++n;
        } while (pages[n >> 12][n & 4095]);
    }
    unsigned size = len + 1;
    unk24 = 0;
    if (size > unk28)
    {
        if (unk2c)
            GMemory::Free(unk2c);
        unk28 = size;
        unk2c = size ? (unsigned char *)GMemory::Alloc(size) : 0;
    }
    unk24 = size;
    for (unsigned i = 0; i < unk24; ++i)
        unk2c[i] = r->byte(pos + i);
    unsigned n = unk24 + pos;
    unk30 = r->word(n);
    n += 2;
    unk34 = r->word(n);
    n += 2;
    unk38 = (float)(short)r->word(n);
    n += 2;
    unk3c = (float)(short)r->word(n);
    n += 2;
    unk40 = (float)(short)r->word(n);
    n += 2;
    unsigned count = r->GetByte(n);
    unk14 = count;
    n += 4;
    unsigned &offset = n;
    offset = offset + r->GetByte(offset) + 4;
    unk18 = offset;
    unsigned v = unk18 + count * 8;
    v += r->FUN_0095DEE0(v, &unk1c);
    unk20 = v;
    return unk1c * 6 - pos + v;
}
