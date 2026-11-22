#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
static int s_messageObserverClassInfoGuard;

namespace SmartData {
class SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

class CCArea {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};


Messages::ClassInfo Messages::MessageObserver::s_classInfo;
SmartData::SmartObject::ClassNode SmartData::SmartObject::s_classInfo;
int SmartData::SmartObject::GetClassInfo::s_guard;
CCArea::ClassNode CCArea::s_classInfo;

// FUNCTION: 0x0067A5E0
void* CCArea::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            if ((s_messageObserverClassInfoGuard & 1) == 0) {
                s_messageObserverClassInfoGuard = s_messageObserverClassInfoGuard | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
