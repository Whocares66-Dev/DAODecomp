// Candidate for 0x0067B390 CCArea::UnloadRooms.

#include "IAreaLayout.h"  // verified class header (tools/adopt.py)


class CCArea {
public:
    int pad0[0x658 / 4];
    IAreaLayout* areaLayout;
    void UnloadRooms();
};

// FUNCTION: 0x0067B390
void CCArea::UnloadRooms()
{
    if (areaLayout)
        areaLayout->UnloadRooms();
}
