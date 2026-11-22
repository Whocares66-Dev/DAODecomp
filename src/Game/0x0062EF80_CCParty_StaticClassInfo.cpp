#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// The observer header embeds its own declaration of the receiver base.
#define MessageReceiver MessageObserverReceiverBase
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
typedef Messages::ClassInfo ClassInfo;

// Shared lazy-initialization guard used by MessageObserver::GetClassInfo.
extern unsigned int DAT_00C1D1B4;

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

class CCParty {
public:
    static ClassInfo s_classInfo;
    static ClassInfo* StaticClassInfo();
};

// FUNCTION: 0x0062EF80
ClassInfo* CCParty::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            if ((DAT_00C1D1B4 & 1) == 0) {
                DAT_00C1D1B4 |= 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
