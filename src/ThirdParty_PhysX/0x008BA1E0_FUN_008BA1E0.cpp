namespace NXU
{
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void FUN_008BA1E0(unsigned value, const char *name, bool attribute);
};
} // namespace NXU
// Writes an unsigned value as an attribute or an indented element.
// FUNCTION: 0x008BA1E0
void NXU::SchemaBlock::FUN_008BA1E0(unsigned value, const char *name, bool attribute)
{
    if (attribute)
    {
        add(1, " %s=\"%u\"", name, value);
    }
    else
    {
        int count = unk28 + 1;
        for (int i = 0; i < count; ++i)
        {
            add(0, "  ");
        }
        add(0, "<%s>%u</%s>\r\n", name, value, name);
    }
}
