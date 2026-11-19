struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Messages {
class MessageReceiver {
public:
    static ClassInfo s_classInfo;
};
class MessageObserver {
public:
    // function-local static guard of MessageObserver::GetClassInfo
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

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
            if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        ConversationData::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
