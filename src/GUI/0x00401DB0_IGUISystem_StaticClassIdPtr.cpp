#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// The observer header carries a separate receiver declaration with pointer returns.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver

typedef Messages::ClassInfo ClassInfo;

inline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
}

namespace SmartData {
class SmartObject {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class IGUISystem : public SmartData::SmartObject {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassIdPtr();
};

// FUNCTION: 0x00401DB0
void* IGUISystem::StaticClassIdPtr()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo();
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        IGUISystem::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &IGUISystem::s_classInfo;
}
