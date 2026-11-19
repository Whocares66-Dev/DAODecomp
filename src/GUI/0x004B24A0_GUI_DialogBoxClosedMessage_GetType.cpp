// Candidate for 0x004B24A0 GUI::DialogBoxClosedMessage::GetType.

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
class DialogBoxClosedMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};
}

// FUNCTION: 0x004B24A0
void* GUI::DialogBoxClosedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
