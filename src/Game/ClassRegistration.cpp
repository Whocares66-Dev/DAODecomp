#include "TutorialControl.h"
#include "Journal.h"
#include "Store.h"

#undef RegisterClass

// Keep the original register result for these side-effect-only overrides.

// FUNCTION: 0x00693C70
void TutorialControl::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        TutorialControl::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x006F6110
void Journal::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Journal::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007ED810
void Store::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Store::RegisterMessageHandlers();
    }
}
