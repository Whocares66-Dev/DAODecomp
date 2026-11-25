#include "ECBase/ECDynArray.h"
// Candidate for 0x0067FB70 CCArea::RemoveFromStaticObjectList.


#include "CCArea.h"


// FUNCTION: 0x0067FB70
void CCArea::RemoveFromStaticObjectList(unsigned int id)
{
    staticObjectIds.RemoveValue(id);
}
