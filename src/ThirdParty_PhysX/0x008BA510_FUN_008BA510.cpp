namespace NXU
{
struct Array
{
    unsigned *first, *last, *end;
};
class SchemaBlock
{
  public:
    char pad[0x28];
    int unk28;
    void __cdecl add(int, const char *, ...);
    void FUN_008BA510(Array *, const char *, int);
};
} // namespace NXU
// Writes an array of unsigned values as a formatted XML element.
// FUNCTION: 0x008BA510
void NXU::SchemaBlock::FUN_008BA510(Array *values, const char *name, int unused)
{
    int count = unk28 + 1;
    for (int j = 0; j < count; ++j)
        add(0, "  ");
    add(0, "<%s>", name);
    int lines = 0;
    unsigned i = 0;
    bool broke = false;
    for (; i < (unsigned)(values->last - values->first); ++i)
    {
        add(0, "%u ", values->first[i]);
        unsigned next = i + 1;
        if ((next & 15) == 0)
        {
            add(0, "\r\n");
            count = unk28 + 2;
            for (int j = 0; j < count; ++j)
                add(0, "  ");
            ++lines;
            broke = true;
        }
        else
            broke = false;
    }
    if (!broke && lines)
    {
        add(0, "\r\n");
        count = unk28 + 1;
        for (int j = 0; j < count; ++j)
            add(0, "  ");
    }
    add(0, "</%s>\r\n", name);
}
