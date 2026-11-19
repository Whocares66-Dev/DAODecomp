// Candidate for 0x005256E0 GUI::RunClientScriptMessage::CreateDefault.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual void unk3();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
    virtual ~GUIMessage();
};

class RunClientScriptMessage : public GUI::GUIMessage {
public:
    RunClientScriptMessage();
    RunClientScriptMessage(const RunClientScriptMessage& other);
    virtual ~RunClientScriptMessage();
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    static void* CreateDefault();
    int unk4[6];
    std::wstring name;
};
}

// FUNCTION: 0x005256E0
void* GUI::RunClientScriptMessage::CreateDefault()
{
    return new RunClientScriptMessage();
}
