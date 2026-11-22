#include "Messages/MessageReceiver.h"

// MessageObserver.h supplies its own receiver base with class-info pointer returns.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver

typedef Messages::ClassInfo ClassInfo;

__forceinline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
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

class SaveLoadProxy : public SmartData::SmartObject {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x006CB690
void* SaveLoadProxy::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo();
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
