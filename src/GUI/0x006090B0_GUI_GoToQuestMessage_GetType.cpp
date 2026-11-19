namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GoToQuestMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
    struct GetTypeGuard {
        static unsigned int s_guard;
    };
};
}

// FUNCTION: 0x006090B0
void* GUI::GoToQuestMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
