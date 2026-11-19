// Candidate for 0x0064CAF0 GameMode::StaticClassInfo.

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

class GameMode {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x0064CAF0
void* GameMode::StaticClassInfo()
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
        GameMode::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &GameMode::s_classInfo;
}
