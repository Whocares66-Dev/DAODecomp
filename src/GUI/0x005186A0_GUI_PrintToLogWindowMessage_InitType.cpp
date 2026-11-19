// Candidate for 0x00525A30 GUI::PrintToLogWindowMessage::InitType.

namespace Messages {
struct ClassInfo {
    int id;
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
    struct GetType {
        static unsigned int s_guard;
    };
};

class PrintToLogWindowMessage {
public:
    void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

// FUNCTION: 0x005186A0
void GUI::PrintToLogWindowMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0) {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0) {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
