// Candidate for 0x005D4110 SaveGameMessage::SaveGameMessage.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static int s_instanceCount;
};
}

class SaveGameMessage : public Messages::Message {
public:
    SaveGameMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read(void* stream);
    int saveField4;
    int saveField8;
    std::wstring name;
};

// FUNCTION: 0x005D4110
SaveGameMessage::SaveGameMessage()
    : Messages::Message(), saveField4(0), saveField8(0), name()
{
}
