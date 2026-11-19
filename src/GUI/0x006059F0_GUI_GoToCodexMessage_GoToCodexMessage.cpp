// Candidate for 0x006059F0 GUI::GoToCodexMessage::GoToCodexMessage. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage(const GoToCodexMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    std::wstring text;
};
}

// FUNCTION: 0x006059F0
GUI::GoToCodexMessage::GoToCodexMessage(const GoToCodexMessage& other)
    : Messages::Message(other), text(other.text)
{
}
