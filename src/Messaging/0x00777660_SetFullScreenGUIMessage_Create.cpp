// Candidate for 0x00777660 SetFullScreenGUIMessage::Create.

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
    int unk0C[6];
    static void * Create();
};

// FUNCTION: 0x00777660
void * SetFullScreenGUIMessage::Create()
{
    return new SetFullScreenGUIMessage();
}
