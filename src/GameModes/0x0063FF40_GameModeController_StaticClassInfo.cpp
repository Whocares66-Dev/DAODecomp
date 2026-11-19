struct ClassInfoRecord {
    int classId;
    ClassInfoRecord* parent;
};

namespace Messages {
class MessageReceiver {
public:
    static ClassInfoRecord s_classInfo;
};
class MessageObserver {
public:
    static ClassInfoRecord s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

namespace SmartData {
class SmartObject {
public:
    static ClassInfoRecord s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

class GameModeController {
public:
    static ClassInfoRecord s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x0063FF40
void* GameModeController::StaticClassInfo() {
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        GameModeController::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &GameModeController::s_classInfo;
}
