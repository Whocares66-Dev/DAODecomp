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
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

namespace SmartData {
class SmartObject {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class IGUISystem : public SmartData::SmartObject {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassIdPtr();
};

// FUNCTION: 0x00401DB0
void* IGUISystem::StaticClassIdPtr()
{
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
        IGUISystem::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &IGUISystem::s_classInfo;
}
