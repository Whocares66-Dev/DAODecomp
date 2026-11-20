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
class RunConsoleCommandMessage {
public:
    Messages::Message base;
    std::wstring text;
    ~RunConsoleCommandMessage();
};
}

// FUNCTION: 0x00525240
GUI::RunConsoleCommandMessage::~RunConsoleCommandMessage()
{
}
