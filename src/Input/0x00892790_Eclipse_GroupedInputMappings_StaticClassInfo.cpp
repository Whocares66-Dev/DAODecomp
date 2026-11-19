// Candidate for 0x00892790 Eclipse::GroupedInputMappings::StaticClassInfo.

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

namespace Eclipse {
class GroupedInputMappings {
public:
    GroupedInputMappings(const GroupedInputMappings& other);
    GroupedInputMappings* Clone();
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
    char pad0[0xe8];
};
}

// FUNCTION: 0x00892790
void* Eclipse::GroupedInputMappings::StaticClassInfo()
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
