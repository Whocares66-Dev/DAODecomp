#include "SmartData/SmartObject.h"
#include "SaveLoadProxy.h"



// FUNCTION: 0x006D06B0
void* SaveLoadProxy::Clone()
{
    return new SaveLoadProxy(*this);
}
