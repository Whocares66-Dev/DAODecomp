#include "SmartData/Attribute.h"
#include "CItem.h"
#include "CGameObject.h"

class CCObject : public CGameObject {
public:
    char pad0[0x440 - sizeof(CGameObject)];
};

class CCItem : public CCObject, public CItem {
public:
    virtual void SetBaseItem(unsigned short baseItem);
};

// FUNCTION: 0x00752B10
void CCItem::SetBaseItem(unsigned short baseItem)
{
    CItem::SetBaseItem(baseItem);
    this->vf64();
}
