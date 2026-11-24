#include "ECBase/ECDynArray.h"
// Candidate for 0x0067FB70 CCArea::RemoveFromStaticObjectList.


class CCArea {
public:
    int pad0[0x670 / 4];
    ECBase::ECDynArray<unsigned int> staticObjectIds;
    void RemoveFromStaticObjectList(unsigned int id);
};

// FUNCTION: 0x0067FB70
void CCArea::RemoveFromStaticObjectList(unsigned int id)
{
    staticObjectIds.RemoveValue(id);
}
