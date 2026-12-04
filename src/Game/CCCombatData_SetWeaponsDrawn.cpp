// The original translation unit of the object 0x007C33D0..0x007C3410 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "WeaponSetRecord.h"
#include "CombatTreeSetRecord.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "CCObject.h"
#include "CGameEffect.h"
#include "Equipment.h"
#include "StringPairEntry.h"
#include "ThreatEntry.h"
#include "ECBase/ECDynArrayOps.h"

// FUNCTION: 0x007C33D0
void CCCombatData::SetWeaponsDrawn(unsigned char drawn, int which)
{
    switch (which)
    {
    case 0:
        mainHandDrawn = drawn;
        offHandDrawn = drawn;
        break;
    case 1:
        mainHandDrawn = drawn;
        break;
    case 2:
        offHandDrawn = drawn;
        break;
    }
}

// The weapon styles' tree and overlay names (the exe builds each with WeaponSetRecord's constructor 0x007C3410).

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
