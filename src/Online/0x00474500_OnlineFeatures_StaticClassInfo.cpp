// Candidate for 0x00474500 OnlineFeatures::StaticClassInfo.

#include "Messages/MessageReceiver.h"

// MessageObserver.h embeds a receiver declaration with different return types.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver

extern unsigned int DAT_00C1D1B4;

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

class OnlineFeatures {
public:
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00474500
void* OnlineFeatures::StaticClassInfo()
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
