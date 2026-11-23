namespace NXU {
const char* fstring(float, int);
class SchemaBlock {
public:
    char pad0[0x28];
    int unk28;
    void add(int, const char*, ...);
    void store(float value, const char* name, bool attribute);
};
}
// FUNCTION: 0x008BA2C0
void NXU::SchemaBlock::store(float value, const char* name, bool attribute)
{
    if (attribute) {
        add(1, " %s=\"%s\"", name, fstring(value, 0));
    } else {
        int count = unk28 + 1;
        for (int i = 0; i < count; ++i)
            add(0, "  ");
        add(0, "<%s>%s</%s>\r\n", name, fstring(value, 0), name);
    }
}
