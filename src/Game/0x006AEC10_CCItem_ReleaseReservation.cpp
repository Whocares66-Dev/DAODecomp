#include "ECBase/ECDynArray.h"
// Candidate for 0x006AEC10 CCItem::ReleaseReservation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


class CCItem {
public:
    int pad0[0x6EC / 4];
    ECBase::ECDynArray<unsigned int> reservations;
    void ReleaseReservation(unsigned int creatureId);
};

// FUNCTION: 0x006AEC10
void CCItem::ReleaseReservation(unsigned int creatureId)
{
    reservations.RemoveValue(creatureId);
}
