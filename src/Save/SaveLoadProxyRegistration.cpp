#include "SaveLoadProxy.h"

// FUNCTION: 0x006D2210
void SaveLoadProxy::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        SaveLoadProxy::RegisterMessageHandlers();
    }
}
