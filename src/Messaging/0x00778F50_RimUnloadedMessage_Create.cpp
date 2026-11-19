namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
};
}

namespace std {
struct wstring {
    void* ptr;
    wstring();
    ~wstring();
};
}

class RimUnloadedMessage : public Messages::GameMessage {
public:
    RimUnloadedMessage();
    virtual void vf1C();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimUnloadedMessage();
    virtual void Read_UInt(void* stream);
    std::wstring name;
    int pad0[6];
};

// FUNCTION: 0x00778F50
void * RimUnloadedMessage_Create()
{
    return new RimUnloadedMessage();
}
