namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[6];
};
}

namespace Messages {
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class Message {
public:
    Message();
    Message(const Message& other);
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual ~Message();
    virtual void Read(void* ar);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class RunConsoleCommandMessage : public GUI::GUIMessage {
public:
    RunConsoleCommandMessage();
    RunConsoleCommandMessage(const RunConsoleCommandMessage& other);
    virtual int GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void* ar);
    std::wstring text;
    int unk1C;
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

// FUNCTION: 0x00525B70
void GUI::RunConsoleCommandMessage::InitType()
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
