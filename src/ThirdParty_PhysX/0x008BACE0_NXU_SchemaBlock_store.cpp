#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace NXU
{
const char *fstring(float, int);
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void store(const NxQuat &value, const char *name, bool attribute);
};
} // namespace NXU
// FUNCTION: 0x008BACE0
void NXU::SchemaBlock::store(const NxQuat &value, const char *name, bool attribute)
{
    if (attribute)
    {
        add(1, " %s=\"%s %s %s  %s\"", name, fstring(value.x, 0), fstring(value.y, 0), fstring(value.z, 0),
            fstring(value.w, 0));
    }
    else
    {
        int count = unk28 + 1;
        for (int i = 0; i < count; ++i)
            add(0, "  ");
        add(0, "<%s>%s %s %s  %s</%s>\r\n", name, fstring(value.x, 0), fstring(value.y, 0), fstring(value.z, 0),
            fstring(value.w, 0), name);
    }
}
