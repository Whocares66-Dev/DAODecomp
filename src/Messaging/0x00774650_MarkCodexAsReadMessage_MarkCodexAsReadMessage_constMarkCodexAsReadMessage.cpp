// Candidate for 0x00774650 MarkCodexAsReadMessage::MarkCodexAsReadMessage_copy.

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
};

// FUNCTION: 0x00774650
MarkCodexAsReadMessage::MarkCodexAsReadMessage(const MarkCodexAsReadMessage& other)
    : Messages::GameMessage(other), name(other.name)
{
}
