#include "CastRecord.h"
extern ECBase::ECString g_emptyString;
#define unk0 ability
#define unk4 targetId
#define unk8 result
#define locX location.x
#define locY location.y
#define locZ location.z
// FUNCTION: 0x00695420
void CastRecord::Reset()
{
    *(volatile int *)&unk0 = 0;
    *(volatile int *)&unk4 = -1;
    *(volatile unsigned int *)&unk8 = 0x80000000;
    *(volatile int *)&impactCounter = 1;
    *(volatile float *)&locX = 0.0f;
    *(volatile float *)&locY = 0.0f;
    *(volatile float *)&locZ = 0.0f;
    eventName = g_emptyString;
    itemId = 0xffffffff;
    targetHook = 0;
}
#undef unk0
#undef unk4
#undef unk8
#undef locX
#undef locY
#undef locZ
// FUNCTION: 0x00696690
CastRecord::CastRecord() : location(0.0f, 0.0f, 0.0f)
{
    *(volatile int *)&ability = 0;
    *(volatile unsigned int *)&targetId = 0xffffffff;
    *(volatile int *)&result = (int)0x80000000;
    *(volatile int *)&impactCounter = 1;
    *(volatile float *)&location.x = 0.0f;
    *(volatile float *)&location.y = 0.0f;
    *(volatile float *)&location.z = 0.0f;
    eventName = g_emptyString;
    itemId = 0xffffffff;
    targetHook = 0;
}
// FUNCTION: 0x0069EBF0
CastRecord &CastRecord::operator=(const CastRecord &other)
{
    const CastRecord *o = &other;
    ability = o->ability;
    targetId = o->targetId;
    result = o->result;
    impactCounter = o->impactCounter;
    _mm_store_ps(&location.x, _mm_load_ps(&o->location.x));
    eventName = o->eventName;
    itemId = o->itemId;
    targetHook = o->targetHook;
    return *this;
}
