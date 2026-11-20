namespace NXU {
const char* fstring(float, int);
class SchemaBlock {
public:
    char pad0[0x28];
    int unk28;
    void add(int, const char*, ...);
    void store(const float* value, const char* name, bool attribute);
};
}
// FUNCTION: 0x008BA850
void NXU::SchemaBlock::store(const float* value, const char* name, bool attribute)
{
    struct Values { float x, y, z, w; };
    Values v = { value[0], value[1], value[2], value[3] };
    if (attribute) {
        add(1, " %s=\"%s %s %s %s\"", name, fstring(v.x, 0), fstring(v.y, 0), fstring(v.z, 0), fstring(v.w, 0));
    } else {
        int count = unk28 + 1;
        for (int i = 0; i < count; ++i) add(0, "  ");
        add(0, "<%s>%s %s %s %s</%s>\r\n", name, fstring(v.x, 0), fstring(v.y, 0), fstring(v.z, 0), fstring(v.w, 0), name);
    }
}

