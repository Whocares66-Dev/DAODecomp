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
    virtual Message* Clone();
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
    virtual RunClientScriptMessage* Clone();
    virtual void InitType();
    int unk4[6];
    std::wstring name;
};
}

// FUNCTION: 0x00525C50
GUI::RunClientScriptMessage* GUI::RunClientScriptMessage::Clone()
{
    return new RunClientScriptMessage(*this);
}
