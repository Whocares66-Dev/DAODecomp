namespace NXU
{
struct FloatArray
{
    float *first;
    float *last;
};
const char *fstring(float, int);
class SchemaBlock
{
  public:
    char pad[0x28];
    int unk28;
    void add(int, const char *, ...);
    void FUN_008BA3D0(FloatArray *, const char *, int);
};
} // namespace NXU
// Writes a formatted array of floats within an XML element.
// FUNCTION: 0x008BA3D0
void NXU::SchemaBlock::FUN_008BA3D0(FloatArray *values, const char *name, int unused)
{
    int n = unk28 + 1;
    for (int j = 0; j < n; ++j)
        add(0, "  ");
    add(0, "<%s>", name);

    int lines = 0;
    bool ended = false;
    unsigned i = 0;
    if (i < (unsigned)(values->last - values->first))
    {

        do
        {
            add(0, "%s ", fstring(values->first[i], 0));

            if (((i + 1) & 15) == 0)
            {
                add(0, "\r\n");
                int count = unk28 + 2;
                for (int j = 0; j < count; ++j)
                    add(0, "  ");
                ++lines;
                ended = true;
            }
            else
                ended = false;
            ++i;
        } while (i < (unsigned)(values->last - values->first));
        if (!ended && lines)
        {
            add(0, "\r\n");
            int count = unk28 + 1;
            for (int j = 0; j < count; ++j)
                add(0, "  ");
        }
    }
    add(0, "</%s>\r\n", name);
}
