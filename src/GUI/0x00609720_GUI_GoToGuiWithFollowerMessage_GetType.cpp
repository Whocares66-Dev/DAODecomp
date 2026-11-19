// Candidate for 0x00609720 GUI::GoToGuiWithFollowerMessage::GetType.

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
class GoToGuiWithFollowerMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};
}

// FUNCTION: 0x00609720
void* GUI::GoToGuiWithFollowerMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
