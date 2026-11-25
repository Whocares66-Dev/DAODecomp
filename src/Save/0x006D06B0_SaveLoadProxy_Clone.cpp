#include "SmartData/SmartObject.h"
#include "SaveLoadProxy.h"



// FUNCTION: 0x006D06B0
SmartData::SmartObject* SaveLoadProxy::Clone()
{
    return new SaveLoadProxy(*this);
}
