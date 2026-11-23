// Candidate for 0x00692E00 TutorialControl::StaticClassInfo.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"

typedef Messages::ClassInfo ClassRecord;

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
    static ClassRecord s_classInfo;
    static ClassRecord* GetClassInfo() {
        static int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo();
            s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

class TutorialControl {
public:
    static ClassRecord s_classInfo;
    static ClassRecord* StaticClassInfo();
};

// FUNCTION: 0x00692E00
ClassRecord* TutorialControl::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        SmartData::SmartObject::GetClassInfo();
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
