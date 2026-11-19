// Candidate for 0x00717D60 AreaTransitionMessage::AreaTransitionMessage. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char pad[0x1C];
};
}

namespace Messages {
class Message {
public:
    Message();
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
    AreaTransitionMessage();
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

// FUNCTION: 0x00717D60
AreaTransitionMessage::AreaTransitionMessage()
{
    toPinIndex = 0;
}
