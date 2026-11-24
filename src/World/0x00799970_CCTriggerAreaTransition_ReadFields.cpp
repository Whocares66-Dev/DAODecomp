#include "CCTriggerAreaTransition.h"
class CResGFF {
public:
    unsigned short ReadFieldWORD(unsigned int* structHandle, char* label, int* success, unsigned short defaultValue);
};



// FUNCTION: 0x00799970
int CCTriggerAreaTransition::ReadFields(CResGFF* a1, unsigned int* a2, unsigned int a3)
{
    CCTrigger::ReadFields((CResGFF*)a1, (unsigned int*)a2, (unsigned int)a3);
    unsigned short v = ((CResGFF*)a1)->ReadFieldWORD((unsigned int*)a2, "LoadScreenID", (int*)&a3, 0);
    this->loadScreenId = v;
    return 1;
}
