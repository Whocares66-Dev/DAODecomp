#include "ObjectTimer.h"  // verified class header (tools/adopt.py)
#include "CSAreaList.h"  // verified class header (tools/adopt.py)




class CCModule {
public:
    char pad0[0x2CC];
    CSAreaList* areaList;
    char pad1[0x488 - 0x2D0];
    ObjectTimer* timer;
    void UpdateAreaList();
};

// FUNCTION: 0x005FE200
void CCModule::UpdateAreaList()
{
    if (areaList != 0) {
        if (areaList->UpdateStep() == 0) {
            timer->Update();
            return;
        }
    }
}
