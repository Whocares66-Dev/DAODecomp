// Candidate for 0x005DD750 CClientOptions::StaticClassInfo.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#define GetClassInfo() GetClassInfo(); struct GetClassInfo { static unsigned int s_guard; }; static void DeclareClassInfoGuard()
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
struct ClassInfo {
    int id;
    void* parent;
};

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};
}

class CClientOptions {
public:
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x005DD750
void* CClientOptions::StaticClassInfo()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        CClientOptions::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &CClientOptions::s_classInfo;
}
