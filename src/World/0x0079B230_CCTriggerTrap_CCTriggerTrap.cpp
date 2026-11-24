#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// The executable uses the base implementations in these two slots.

class CCTrigger : public CCObject {
public:
    virtual int RestoreState();                   // folded stub 0x005BDCF0
    virtual int Update();                         // 0x00798DB0
    virtual int ContainsPoint(void* point);
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual void RemoveFromArea();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    CCTrigger();
    virtual ~CCTrigger();
    char pad[0x510 - sizeof(CCObject)];
};

class CCTriggerTrap : public CCTrigger {
public:
    CCTriggerTrap();
    virtual ~CCTriggerTrap();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    int trapDetectable;
    int trapDisarmable;
    int trapDetection;
    int trapDisarm;
    int unk520;
};

// FUNCTION: 0x0079B230
CCTriggerTrap::CCTriggerTrap()
{
    trapDetectable = 1;
    trapDisarmable = 1;
    trapDetection = 0;
    trapDisarm = 0;
    unk520 = -1;
}
