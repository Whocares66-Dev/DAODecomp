#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "PRCGUIShared.h"

// These overrides leave the original return register unspecified on
// fallthrough.

// FUNCTION: 0x0048D4B0
void OnlineFeatures::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        OnlineFeatures::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x004AF550
void ContentManager::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x004B4E30
void PRCGUIShared::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        PRCGUIShared::RegisterMessageHandlers();
    }
}
