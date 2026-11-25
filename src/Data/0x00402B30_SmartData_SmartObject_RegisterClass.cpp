#include "SmartData/SmartObject.h"

// FUNCTION: 0x00402B30
// StaticClassInfo() inline, then MessageObserver::RegisterClass (0x00402A90, its class info's guarded link) inline.
int SmartData::SmartObject::RegisterClass()
{
    if (StaticClassInfo()->id == -1) {
        MessageObserverClassInfo();
    }
    return (int)&Messages::MessageReceiver::s_classInfo;
}
