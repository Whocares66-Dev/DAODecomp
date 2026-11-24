#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// Candidate for 0x0079B2C0 CCTriggerAreaTransition::CCTriggerAreaTransition.
// SmartObject's vtable uses the base definitions of these two methods.
// Keep their signatures and absorb the pure specifiers as in SmartObject's constructors.
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
// The CCObject implementation identifies the effect visual slot by this name.
// Observable.h supplies a smaller declaration of its observer pointer target.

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
    int pad0[(0x510 - 0x440) / 4];
};

class CCTriggerAreaTransition : public CCTrigger {
public:
    CCTriggerAreaTransition();
    virtual ~CCTriggerAreaTransition();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a, void* b, void* c);
    unsigned short loadScreenId;
};

// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}
