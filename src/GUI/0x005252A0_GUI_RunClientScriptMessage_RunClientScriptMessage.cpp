// Candidate for 0x005252A0 GUI::RunClientScriptMessage::RunClientScriptMessage.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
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
    virtual ~RunClientScriptMessage();
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    std::wstring name;
};
}

// FUNCTION: 0x005252A0
GUI::RunClientScriptMessage::RunClientScriptMessage()
{
}
