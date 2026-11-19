// Candidate for 0x00525300 GUI::RunClientScriptMessage::RunClientScriptMessage(const RunClientScriptMessage&).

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
    std::wstring name;
};
}

// FUNCTION: 0x00525300
GUI::RunClientScriptMessage::RunClientScriptMessage(const RunClientScriptMessage& other)
    : GUI::GUIMessage(other), name(other.name)
{
}
