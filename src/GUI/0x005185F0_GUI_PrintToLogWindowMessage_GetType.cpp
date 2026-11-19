// Candidate for 0x00525830 GUI::PrintToLogWindowMessage::GetType.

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
class GUIMessage {
public:
    static Messages::ClassInfo s_classInfo;
};

class PrintToLogWindowMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};
}

extern unsigned int DAT_00C313B8;

// FUNCTION: 0x005185F0
void* GUI::PrintToLogWindowMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C313B8 & 1) == 0) {
            DAT_00C313B8 = DAT_00C313B8 | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}
