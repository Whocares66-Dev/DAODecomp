namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int data[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
    GUIMessage(const GUIMessage& other) : Messages::Message(other) {}
};

class PrintToLogWindowMessage : public GUI::GUIMessage {
public:
    PrintToLogWindowMessage(const PrintToLogWindowMessage& other);
    PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void* archive);
    std::wstring text4;
    std::wstring text20;
    bool unk3C;
};
}

// FUNCTION: 0x005183E0
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const PrintToLogWindowMessage& other)
    : GUI::GUIMessage(other), text4(other.text4), text20(other.text20), unk3C(other.unk3C)
{
}
