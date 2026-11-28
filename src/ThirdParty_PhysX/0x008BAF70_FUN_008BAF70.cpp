namespace NXU
{
struct Triple
{
    unsigned a, b, c;
};
struct Array
{
    Triple *first;
    Triple *last;
    Triple *end;
};
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void FUN_008BAF70(Array *, const char *, int);
};
} // namespace NXU
// Writes an array of triples as a formatted XML element.
// FUNCTION: 0x008BAF70
void NXU::SchemaBlock::FUN_008BAF70(Array *values, const char *name, int)
{
    int n = unk28 + 1;
    for (int i = 0; i < n; ++i)
        add(0, "  ");
    add(0, "<%s>", name);
    unsigned lines = 0;
    bool newline = false;
    for (unsigned i = 0; i < (unsigned)(values->last - values->first); ++i)
    {
        Triple &t = values->first[i];
        add(0, "%u %u %u  ", t.a, t.b, t.c);
        if ((i + 1) % 4 == 0)
        {
            add(0, "\r\n");
            int count = unk28 + 2;
            for (int j = 0; j < count; ++j)
                add(0, "  ");
            ++lines;
            newline = true;
        }
        else
            newline = false;
    }
    if (!newline && lines)
    {
        add(0, "\r\n");
        int count = unk28 + 1;
        for (int j = 0; j < count; ++j)
            add(0, "  ");
    }
    add(0, "</%s>\r\n", name);
}
