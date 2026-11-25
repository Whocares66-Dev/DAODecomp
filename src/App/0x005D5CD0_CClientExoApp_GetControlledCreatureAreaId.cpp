// Candidate for 0x005D5CD0 CClientExoApp::GetControlledCreatureAreaId.

#include "CClientExoApp.h"
class CCreature {
public:
    char pad0[0x254];
    unsigned int areaId;
};


// FUNCTION: 0x005D5CD0
unsigned int CClientExoApp::GetControlledCreatureAreaId()
{
    unsigned int r = 0xffffffff;
    CCreature* c = (CCreature *)(GetControlledCreature());
    if (c != 0) {
        r = c->areaId;
    }
    return r;
}
