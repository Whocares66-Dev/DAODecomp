// Candidate for 0x00525AC0 GUI::RunConsoleCommandMessage::GetType.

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
class GUIMessage : public Messages::Message {
public:
    __forceinline Messages::ClassInfo* GetType()
    {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
    static Messages::ClassInfo s_classInfo;
};

class RunConsoleCommandMessage : public GUI::GUIMessage {
public:
    Messages::ClassInfo* GetType();
    static Messages::ClassInfo s_classInfo;
};
}

// FUNCTION: 0x00525AC0
Messages::ClassInfo* GUI::RunConsoleCommandMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GUI::GUIMessage::GetType();
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}
