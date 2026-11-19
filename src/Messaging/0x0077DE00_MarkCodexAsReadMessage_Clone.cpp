// Candidate for 0x0077DE00 MarkCodexAsReadMessage::Clone.

namespace std {
struct wstring {
    wstring();
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class MarkCodexAsReadMessage : public Messages::GameMessage {
public:
    MarkCodexAsReadMessage();
    MarkCodexAsReadMessage(const MarkCodexAsReadMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~MarkCodexAsReadMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
    int unk18[6];
    static void* Create();
};

// FUNCTION: 0x0077DE00
void * MarkCodexAsReadMessage::Clone()
{
    return new MarkCodexAsReadMessage(*this);
}
