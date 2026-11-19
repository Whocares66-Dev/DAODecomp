// Candidate for 0x007AC3E0 PartyTactics::StaticClassInfo.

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
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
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

class PartyTactics {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x007AC3E0
void* PartyTactics::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::GetClassInfo::s_guard |= 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
