#include <string.h>
namespace NXU
{
struct Entry
{
    const char *name;
    int pad04[7];
    void *value;
};
struct Collection
{
    int pad0[116];
    Entry **first;
    Entry **volatile last;
};
class CustomCopy
{
  public:
    int unk0;
    Collection *collection;
    void *FUN_008BC910(const char *name);
};
} // namespace NXU
// Finds the value associated with a matching name in the collection.
// FUNCTION: 0x008BC910
void *NXU::CustomCopy::FUN_008BC910(const char *name)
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
                    result = entry->value;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
