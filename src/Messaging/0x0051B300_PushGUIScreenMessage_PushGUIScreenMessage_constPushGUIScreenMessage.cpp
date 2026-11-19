// Candidate for 0x0051B300 PushGUIScreenMessage::PushGUIScreenMessage_copy

namespace std {
struct wstring {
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
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class PushGUIScreenMessage : public Messages::Message {
public:
    PushGUIScreenMessage();
    PushGUIScreenMessage(const PushGUIScreenMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~PushGUIScreenMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
};

// FUNCTION: 0x0051B300
PushGUIScreenMessage::PushGUIScreenMessage(const PushGUIScreenMessage& other)
    : Messages::Message(other), name(other.name)
{
}
