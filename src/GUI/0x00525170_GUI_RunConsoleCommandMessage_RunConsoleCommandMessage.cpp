// Candidate for 0x00525170 GUI::RunConsoleCommandMessage::RunConsoleCommandMessage.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class Message {
public:
    Message();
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
    virtual int GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void* ar);
    std::wstring text;
};
}

// FUNCTION: 0x00525170
GUI::RunConsoleCommandMessage::RunConsoleCommandMessage()
{
}
