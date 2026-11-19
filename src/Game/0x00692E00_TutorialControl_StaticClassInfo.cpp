// Candidate for 0x00692E00 TutorialControl::StaticClassInfo.

struct ClassRecord {
    int id;
    ClassRecord* parent;
};

namespace Messages {
class MessageReceiver {
public:
    static ClassRecord s_classInfo;
};

class MessageObserver {
public:
    static ClassRecord s_classInfo;
    static ClassRecord* GetClassInfo() {
        static int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = &MessageReceiver::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

namespace SmartData {
class SmartObject {
public:
    static ClassRecord s_classInfo;
    static ClassRecord* GetClassInfo() {
        static int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            Messages::MessageObserver::GetClassInfo();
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
