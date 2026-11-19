namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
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
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};

class GameMessage : public Message {
public:
};
}

class SetSoundSetMessage : public Messages::GameMessage {
public:
    std::wstring name;  // +4
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetSoundSetMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf2C();
};

// FUNCTION: 0x0060AD10
void * SetSoundSetMessage::GetName()
{
    static std::wstring s_name(L"SetSoundSetMessage");
    return &s_name;
}
