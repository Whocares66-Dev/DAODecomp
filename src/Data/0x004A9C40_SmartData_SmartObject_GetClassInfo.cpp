#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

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
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}


Messages::ClassInfo Messages::MessageObserver::s_classInfo;
SmartData::SmartObject::ClassNode SmartData::SmartObject::s_classInfo;

// FUNCTION: 0x004A9C40
void* SmartData::SmartObject::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo();
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    return &s_classInfo;
}
