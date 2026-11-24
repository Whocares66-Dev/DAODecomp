#include "Messages/MessageObserver.h"
// This legacy header declares a different MessageReceiver ABI. Keep its
// declaration isolated from the receiver supplied by MessageObserver.h.
namespace LegacyReceiverHeader {
#include "Messages/MessageReceiver.h"
}

struct ClassInfo {
    int id;
    void* parent;
};

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

class CCPlaceable {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

__forceinline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x0074BEA0
void* CCPlaceable::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            ((Messages::MessageObserver*)0)->Messages::MessageObserver::GetClassInfo();
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
