#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CResGFF {
public:
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
};

class CCTrigger : public CGameObject {
public:
    int pad0[(0x484 - sizeof(CGameObject)) / 4];
    unsigned char cursor;
    unsigned char padc[3];
    int pad1[(0x510 - 0x488) / 4];
    int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
};

class CCTriggerTrap : public CCTrigger {
public:
    int trapDetectable;
    int trapDisarmable;
    int trapDetection;
    int trapDisarm;
    virtual int ReadFields(void* a1, void* a2, void* a3);
};

// FUNCTION: 0x007998C0
int CCTriggerTrap::ReadFields(void* a1, void* a2, void* a3)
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
