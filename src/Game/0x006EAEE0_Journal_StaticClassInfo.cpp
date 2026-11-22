// The legacy receiver header and the observer header describe incompatible
// versions of MessageReceiver; isolate the legacy declaration.
namespace LegacyReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"

struct ClassInfo {
    int id;
    void* parent;
};

inline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static int s_guard;
    return reinterpret_cast<Messages::ClassInfo*>(&s_guard);
}

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

class Journal {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x006EAEE0
void* Journal::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            int& observerGuard = *reinterpret_cast<int*>(static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo());
            if ((observerGuard & 1) == 0) {
                observerGuard |= 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
