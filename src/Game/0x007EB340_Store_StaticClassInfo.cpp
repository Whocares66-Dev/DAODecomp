// Candidate for 0x007EB340 Store::StaticClassInfo.

#include "Messages/MessageReceiver.h"
#include <vector>
// MessageObserver.h carries an incompatible MessageReceiver declaration.
// Isolate that header's declaration family from MessageReceiver.h.
namespace ObserverDeclarations {
#include "Messages/MessageObserver.h"
}

typedef ObserverDeclarations::Messages::ClassInfo ClassInfo;

// The guard belongs to the original GetClassInfo function's local static.
namespace Messages { namespace MessageObserver { namespace GetClassInfo {
extern unsigned int s_guard;
} } }

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};
}

class Store {
public:
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x007EB340
void* Store::StaticClassInfo()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
                ObserverDeclarations::Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &ObserverDeclarations::Messages::MessageObserver::s_classInfo;
        }
        Store::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &Store::s_classInfo;
}
