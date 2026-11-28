#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>

namespace NXU
{
struct HeightFieldEntry
{
    const char *name;
    int pad4[11];
    NxHeightField *heightField;
};
struct Collection
{
    int pad0[20];
    HeightFieldEntry **first;
    HeightFieldEntry **volatile last;
};
class CustomCopy
{
  public:
    Collection *collection;
    NxHeightField *getHeightFieldFromName(const char *name);
};
} // namespace NXU

// FUNCTION: 0x008BC830
NxHeightField *NXU::CustomCopy::getHeightFieldFromName(const char *name)
{
    NxHeightField *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            HeightFieldEntry **p = *(HeightFieldEntry * *volatile *)&c->first;
            do
            {
                HeightFieldEntry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    result = entry->heightField;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
