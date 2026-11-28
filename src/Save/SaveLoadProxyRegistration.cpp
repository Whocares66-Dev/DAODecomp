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
}
#pragma warning(pop)
