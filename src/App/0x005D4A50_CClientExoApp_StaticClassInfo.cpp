// Candidate for 0x005D4A50 CClientExoApp::StaticClassInfo.

#include "Messages/MessageReceiver.h"

// MessageObserver.h supplies a receiver base with class-info pointer returns.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver

typedef Messages::ClassInfo ClassInfo;

inline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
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

class CClientExoApp {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x005D4A50
void* CClientExoApp::StaticClassInfo()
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
