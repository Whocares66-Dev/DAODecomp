// Candidate for 0x00A58330 RimLoadedMessage::RimLoadedMessage_FromName

namespace std {
struct wstring {
    void* wstring_copy(void* source);
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class RimLoadedMessage : public Messages::GameMessage {
public:
    RimLoadedMessage(void* n);
    virtual void* vf18();
    virtual void GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~RimLoadedMessage();
    virtual void Read_UInt(void* stream);
    std::wstring name;
};

// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(void* n)
{
    name.wstring_copy(n);
}
