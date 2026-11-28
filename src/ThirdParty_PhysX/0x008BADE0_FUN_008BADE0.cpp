#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace NXU
{
struct Array
{
    NxVec3 *first;
    NxVec3 *last;
};
const char *fstring(float, int);
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void FUN_008BADE0(Array *, const char *, bool);
};
} // namespace NXU
// Writes an array of vectors as formatted XML text.
// FUNCTION: 0x008BADE0
void NXU::SchemaBlock::FUN_008BADE0(Array *values, const char *name, bool attribute)
{
    int count = unk28 + 1;
    for (int n = 0; n < count; ++n)
        add(0, "  ");
    add(0, "<%s>", name);
    unsigned int lines = 0;
    bool newline;
    unsigned int i = 0;
    if (values->last - values->first)
    {
        do
        {
            NxVec3 *v = values->first;
            add(0, "%s %s %s  ", fstring(v[i].x, 0), fstring(v[i].y, 0), fstring(v[i].z, 0));
            if (((i + 1) & 3) == 0)
            {
                add(0, "\r\n");
                int count = unk28 + 2;
                for (int n = 0; n < count; ++n)
                    add(0, "  ");
                ++lines;
                newline = true;
            }
            else
                newline = false;
            ++i;
        } while (i < (unsigned int)(values->last - values->first));
        if (!newline && lines)
        {
            add(0, "\r\n");
            int count = unk28 + 1;
            for (int n = 0; n < count; ++n)
                add(0, "  ");
        }
    }
    add(0, "</%s>\r\n", name);
}
