namespace NXU
{
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void __cdecl add(int, const char *, ...);
    void FUN_008BA160(int, const char *, bool);
};
} // namespace NXU
// Writes a boolean as an attribute or an indented element.
// FUNCTION: 0x008BA160
void NXU::SchemaBlock::FUN_008BA160(int value, const char *name, bool attribute)
{
    const char *text = "false";
    if (value)
        text = "true";
    if (attribute)
    {
        add(1, " %s=\"%s\"", name, text);
    }
    else
    {
        int limit = unk28 + 1;
        int count = 0;
        while (count < limit)
        {
            add(0, "  ");
            ++count;
        }
        add(0, "<%s>%s</%s>\r\n", name, text, name);
    }
}
