// Candidate for 0x0060A0A0 GUI::StartDraggingMessage::GetType.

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
class StartDraggingMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};
}

// FUNCTION: 0x0060A0A0
void* GUI::StartDraggingMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
