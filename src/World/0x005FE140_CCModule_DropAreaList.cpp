#include "CSAreaList.h"  // verified class header (tools/adopt.py)


class CCModule {
public:
    char pad0[0x2CC];
    CSAreaList* areaList;
    void DropAreaList();
};

// FUNCTION: 0x005FE140
void CCModule::DropAreaList()
{
    if (areaList != 0) {
        delete areaList;
        areaList = 0;
    }
}
