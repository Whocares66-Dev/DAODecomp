namespace std {
struct wstring {
    wstring(const wchar_t* s);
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

class SelectPreviousCreatureTargetMessage : public Messages::GameMessage {
public:
    SelectPreviousCreatureTargetMessage() {}
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x0077B990
void * SelectPreviousCreatureTargetMessage::GetName()
{
    static std::wstring s_name(L"SelectPreviousCreatureTargetMessage");
    return &s_name;
}
