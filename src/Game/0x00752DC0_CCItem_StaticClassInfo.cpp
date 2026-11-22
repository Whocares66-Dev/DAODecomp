// Candidate for 0x00752DC0 CCItem::StaticClassInfo.

#include "Messages/MessageObserver.h"
// The standalone receiver header describes a different legacy receiver ABI.
// Isolate it: MessageObserver.h supplies the receiver used by this hierarchy.
namespace StandaloneReceiverHeader {
#include "Messages/MessageReceiver.h"
}

struct ClassInfo {
    int id;
    ClassInfo* parent;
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

inline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
}

class CCItem {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x00752DC0
void* CCItem::StaticClassInfo()
{
    static int s_guard;

    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            SmartData::SmartObject::s_classInfo.parent = reinterpret_cast<ClassInfo*>(static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo());
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
