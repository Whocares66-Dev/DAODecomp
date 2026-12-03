#include "SaveLoadProxy.h"

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x006D2210
int SaveLoadProxy::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        SaveLoadProxy::RegisterMessageHandlers();
    }
} // HACK(0x006D2210): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)
