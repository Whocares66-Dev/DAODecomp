#include <windows.h>
#include "CSAreaList.h"  // verified class header (tools/adopt.py)

class CCModule {
public:
    char pad0[0x2CC];
    CSAreaList* areaList;
    void CreateAreaList(CResRef* name);
};

// FUNCTION: 0x005FE170
void CCModule::CreateAreaList(CResRef* name)
{
    if (areaList == 0) {
        areaList = new CSAreaList(*(ResRef*)*name);
    }
}
