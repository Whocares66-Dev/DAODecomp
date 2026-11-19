// Candidate for 0x006080C0 GUI::InvokeCallbackMessage::GetType.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class InvokeCallbackMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};
}

extern unsigned int DAT_00c1d264;

// FUNCTION: 0x006080C0
void* GUI::InvokeCallbackMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 = DAT_00c1d264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
