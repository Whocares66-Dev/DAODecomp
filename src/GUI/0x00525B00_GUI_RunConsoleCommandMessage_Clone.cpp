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
class Message {
public:
    Message();
    Message(const Message& other);
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual ~Message();
    virtual void Read(void* ar);
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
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
};
}

// FUNCTION: 0x00525B00
Messages::Message* GUI::RunConsoleCommandMessage::Clone()
{
    return new RunConsoleCommandMessage(*this);
}
