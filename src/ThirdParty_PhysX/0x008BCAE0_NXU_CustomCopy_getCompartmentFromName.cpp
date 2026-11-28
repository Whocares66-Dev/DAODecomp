#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
namespace NXU
{
struct CompartmentEntry
{
    const char *name;
    int pad04[7];
    NxCompartment *compartment;
};
struct Collection
{
    int pad0[92];
    CompartmentEntry **first;
    CompartmentEntry **volatile last;
};
class CustomCopy
{
  public:
    int unk0;
    Collection *collection;
    NxCompartment *getCompartmentFromName(const char *name);
};
} // namespace NXU
// FUNCTION: 0x008BCAE0
NxCompartment *NXU::CustomCopy::getCompartmentFromName(const char *name)
{
    NxCompartment *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            CompartmentEntry **p = *(CompartmentEntry * *volatile *)&c->first;
            do
            {
                CompartmentEntry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    result = entry->compartment;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
