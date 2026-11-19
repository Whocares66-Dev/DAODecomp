// Candidate for 0x006EAE70 SetActiveQuestMessage::SetActiveQuestMessage_copy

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

class SetActiveQuestMessage : public Messages::Message {
public:
    SetActiveQuestMessage();
    SetActiveQuestMessage(const SetActiveQuestMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~SetActiveQuestMessage();
    virtual void Read_UInt(void* stream);
    std::wstring name;
    // vtable slots: 0 GetType 1 Clone 2 InitType 3 vf0C 4 dtor 5 Read_UInt 6 GetName
};

// FUNCTION: 0x006EAE70
SetActiveQuestMessage::SetActiveQuestMessage(const SetActiveQuestMessage& other)
    : Messages::Message(other), name(other.name)
{
}
