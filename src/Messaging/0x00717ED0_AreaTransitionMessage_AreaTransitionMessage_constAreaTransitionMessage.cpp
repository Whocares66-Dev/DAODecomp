namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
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
    virtual void * vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};

class GameMessage : public Message {
public:
};
}

class AreaTransitionMessage : public Messages::GameMessage {
public:
    AreaTransitionMessage(const AreaTransitionMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~AreaTransitionMessage();
    virtual void Read_UInt(void* stream);
    std::wstring fromAreaTag;
    int toPinIndex;
};

// FUNCTION: 0x00717ED0
AreaTransitionMessage::AreaTransitionMessage(const AreaTransitionMessage& other)
    : Messages::GameMessage(other), fromAreaTag(other.fromAreaTag)
{
    toPinIndex = other.toPinIndex;
}
