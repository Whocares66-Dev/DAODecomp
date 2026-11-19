namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};

class MessageReceiver {
public:
    static ClassNode s_classInfo;
};

class MessageObserver {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

class CTlkTable {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};

Messages::ClassNode Messages::MessageReceiver::s_classInfo;
Messages::ClassNode Messages::MessageObserver::s_classInfo;
int Messages::MessageObserver::GetClassInfo::s_guard;
CTlkTable::ClassNode CTlkTable::s_classInfo;
int CTlkTable::GetClassInfo::s_guard;

// FUNCTION: 0x004E6000
void CTlkTable::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    if (s_classInfo.unk0 == -1) {
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        RegisterMessageHandlers();
    }
}
