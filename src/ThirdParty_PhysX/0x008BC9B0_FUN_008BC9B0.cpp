#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
namespace NXU
{
struct Entry
{
    const char *name;
    int pad04[39];
    void *object;
};
struct Collection
{
    int pad0[120];
    Entry **first;
    Entry **volatile last;
};
class CustomCopy
{
  public:
    int unk0;
    Collection *collection;
    void *FUN_008BC9B0(const char *name);
};
} // namespace NXU
// Finds the object associated with a matching name in the collection.
// FUNCTION: 0x008BC9B0
void *NXU::CustomCopy::FUN_008BC9B0(const char *name)
{
    void *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            Entry **p = *(Entry * *volatile *)&c->first;
            do
            {
                Entry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    result = entry->object;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
