#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "CItem.h"
#include "CGameObject.h"



// FUNCTION: 0x00752B10
void CCItem::SetBaseItem(unsigned short baseItem)
{
    CItem::SetBaseItem(baseItem);
    this->vf64();
}
