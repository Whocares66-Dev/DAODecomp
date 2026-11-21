#include "../../include/CastRecord.h"
extern std::wstring g_emptyString;
#define unk0 ability
#define unk4 targetId
#define unk8 result
#define locX location.x
#define locY location.y
#define locZ location.z
#define g_emptyString ((const wchar_t*)&g_emptyString)
// FUNCTION: 0x00695420
void CastRecord::Reset()
{
    *(volatile int*)&unk0 = 0;
    *(volatile int*)&unk4 = -1;
    *(volatile unsigned int*)&unk8 = 0x80000000;
    *(volatile int*)&impactCounter = 1;
    *(volatile float*)&locX = 0.0f;
    *(volatile float*)&locY = 0.0f;
    *(volatile float*)&locZ = 0.0f;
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
#undef g_emptyString
// FUNCTION: 0x00696690
CastRecord::CastRecord()
{
    *(volatile int*)&ability = 0;
    *(volatile unsigned int*)&targetId = 0xffffffff;
    *(volatile int*)&result = (int)0x80000000;
    *(volatile int*)&impactCounter = 1;
    *(volatile float*)&location.x = 0.0f;
    *(volatile float*)&location.y = 0.0f;
    *(volatile float*)&location.z = 0.0f;
    eventName = g_emptyString;
    itemId = 0xffffffff;
    targetHook = 0;
}
// FUNCTION: 0x0069EBF0
void* CastRecord::operator=(void* other)
{
    CastRecord* o = (CastRecord*)other;
    ability = o->ability;
    targetId = o->targetId;
    result = o->result;
    impactCounter = o->impactCounter;
    _mm_store_ps(&location.x, _mm_load_ps(&o->location.x));
    eventName = o->eventName;
    itemId = o->itemId;
    targetHook = o->targetHook;
    return this;
}
