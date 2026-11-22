// The observer header declares its own version of the receiver base class.
#define MessageReceiver MessageObserverReceiverBase
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
extern unsigned int DAT_00C1D1B4;

typedef Messages::ClassInfo ClassInfo;

namespace SmartData {
class SmartObject {
public:
    // function-local static guard of SmartObject::GetClassInfo
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class ConversationData : public SmartData::SmartObject {
public:
    // function-local static guard of StaticMessageReceiverType
    struct StaticMessageReceiverType {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
    static void* StaticMessageReceiverType();
};

// FUNCTION: 0x006902A0
void* ConversationData::StaticMessageReceiverType()
{
    if ((ConversationData::StaticMessageReceiverType::s_guard & 1) == 0) {
        ConversationData::StaticMessageReceiverType::s_guard = ConversationData::StaticMessageReceiverType::s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            if ((DAT_00C1D1B4 & 1) == 0) {
                DAT_00C1D1B4 = DAT_00C1D1B4 | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        ConversationData::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}

