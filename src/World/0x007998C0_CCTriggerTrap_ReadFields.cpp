#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "CCTriggerTrap.h"
class CResGFF {
public:
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
};



// FUNCTION: 0x007998C0
int CCTriggerTrap::ReadFields(CResGFF* a1, unsigned int* a2, unsigned int a3)
{
    CCTrigger::ReadFields((CResGFF*)a1, (unsigned int*)a2, (unsigned int)a3);
    trapDisarmable = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDisarmable", (int*)&a3, 0);
    trapDetectable = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDetectable", (int*)&a3, 0);
    trapDisarm = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDisarm", (int*)&a3, 0);
    trapDetection = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDetection", (int*)&a3, 0);
    cursor = 0;
    this->vf64();
    return true;
}
