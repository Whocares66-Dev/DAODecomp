#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "PRCGUIShared.h"

// These overrides leave the original return register unspecified on
// fallthrough.
#pragma warning(disable : 4715 4716)

// FUNCTION: 0x0048D4B0
int OnlineFeatures::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        OnlineFeatures::RegisterMessageHandlers();
    }
} // HACK(0x0048D4B0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x004AF550
int ContentManager::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        return SmartObject::RegisterClass();
    }
    return reinterpret_cast<int>(info);
}

// FUNCTION: 0x004B4E30
int PRCGUIShared::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        PRCGUIShared::RegisterMessageHandlers();
    }
} // HACK(0x004B4E30): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
