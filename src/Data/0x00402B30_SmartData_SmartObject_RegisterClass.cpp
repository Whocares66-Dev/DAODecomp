namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};

class MessageReceiver {
public:
    static ClassNode s_classInfo;
    virtual void* RegisterClass();
};

class MessageObserver {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

namespace SmartData {
class SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void* RegisterClass();
};
}

Messages::ClassNode Messages::MessageReceiver::s_classInfo;
Messages::ClassNode Messages::MessageObserver::s_classInfo;
int Messages::MessageObserver::GetClassInfo::s_guard;
SmartData::SmartObject::ClassNode SmartData::SmartObject::s_classInfo;
int SmartData::SmartObject::GetClassInfo::s_guard;

// FUNCTION: 0x00402B30
void* SmartData::SmartObject::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    if ((s_classInfo.unk0 == -1) && ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0)) {
        Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
        Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &Messages::MessageReceiver::s_classInfo;
}
