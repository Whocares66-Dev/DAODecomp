#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxArray.h>
#include <stdio.h>
#include <stdlib.h>
namespace NXU
{
class CustomCopy;
class NxCompartmentDesc
{
  public:
    const char *name;
    int pad[7];
    NxCompartment *compartment;
    NxCompartmentDesc();
    void copyFrom(::NxCompartmentDesc &, CustomCopy *);
};
typedef NxArray<NxCompartmentDesc *> Array;
struct Collection
{
    char pad[0x170];
    Array compartments;
};
const char *getGlobalString(const char *);
class CustomCopy
{
  public:
    int unk0;
    Collection *collection;
    const char *getNameFromCompartment(NxCompartment *);
};
} // namespace NXU
__forceinline const char *entryName(NXU::NxCompartmentDesc *p)
{
    return p->name;
}
// FUNCTION: 0x008BE310
const char *NXU::CustomCopy::getNameFromCompartment(NxCompartment *compartment)
{
    const char *result = 0;
    Collection *c = collection;
    if (c && compartment)
    {
        for (unsigned i = 0; i < c->compartments.size(); ++i)
        {
            NxCompartmentDesc *found = c->compartments[i];
            if (found->compartment == compartment)
            {
                result = entryName(found);
                if (result)
                    goto done;
                break;
            }
        }

        ::NxCompartmentDesc desc;
        desc.type = compartment->getType();
        desc.deviceCode = compartment->getDeviceCode();
        desc.gridHashCellSize = compartment->getGridHashCellSize();
        desc.gridHashTablePower = compartment->gridHashTablePower();
        desc.flags = compartment->getFlags();
        desc.timeScale = compartment->getTimeScale();
        NxCompartmentDesc *entry = new NxCompartmentDesc;
        entry->compartment = compartment;
        char buf[512];
        sprintf(buf, "Compartment_%d", collection->compartments.size());
        result = getGlobalString(buf);
        entry->name = result;
        entry->copyFrom(desc, this);
        collection->compartments.pushBack(entry);
    }
done:
    return result;
}
