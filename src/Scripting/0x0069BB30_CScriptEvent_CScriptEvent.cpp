#include <string>
#include "CDataArrays.h"
#include "CScriptEvent.h"




// FUNCTION: 0x0069BB30
CScriptEvent::CScriptEvent(const CDataArrays& dataArrays) : CDataArrays(dataArrays), type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
}
