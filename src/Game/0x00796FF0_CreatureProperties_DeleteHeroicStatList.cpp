// Candidate for 0x00796FF0 CreatureProperties::DeleteHeroicStatList. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECDynArray.h"
class CreatureProperty;

class CreatureProperties {
public:
    void DeleteHeroicStatList();
    int pad0[4];
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
};

// FUNCTION: 0x00796FF0
void CreatureProperties::DeleteHeroicStatList()
{
    heroicProperties.DeleteAllVirtual(false);
}
