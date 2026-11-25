#include "CScriptEvent.h"

// FUNCTION: 0x0069C720
CScriptEvent::~CScriptEvent()
{
    if (attachedPointers != 0) {
        delete attachedPointers;
        attachedPointers = 0;
    }
    if (resourceNames != 0) {
        delete resourceNames;
        resourceNames = 0;
    }
}
