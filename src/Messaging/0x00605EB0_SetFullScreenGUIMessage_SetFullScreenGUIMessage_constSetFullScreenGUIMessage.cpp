// Candidate for 0x00605EB0 SetFullScreenGUIMessage::SetFullScreenGUIMessage_copy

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
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetFullScreenGUIMessage : public Messages::Message {
public:
    SetFullScreenGUIMessage();
    SetFullScreenGUIMessage(const SetFullScreenGUIMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetFullScreenGUIMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
};

// FUNCTION: 0x00605EB0
SetFullScreenGUIMessage::SetFullScreenGUIMessage(const SetFullScreenGUIMessage& other)
    : Messages::Message(other), name(other.name)
{
}
