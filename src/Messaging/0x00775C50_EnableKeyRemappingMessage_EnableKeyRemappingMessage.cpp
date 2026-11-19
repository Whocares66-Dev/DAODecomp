namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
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
}

class EnableKeyRemappingMessage : public Messages::Message {
public:
    EnableKeyRemappingMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~EnableKeyRemappingMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
    int unk20;
};

// FUNCTION: 0x00775C50
EnableKeyRemappingMessage::EnableKeyRemappingMessage()
{
    unk20 = 0;
}
